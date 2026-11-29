// Draw-data digest of the ImPlot3D demo, built with Dear ImGui, ImPlot and ImPlot3D but with no backend.
//
// It renders every ImPlot3D demo section in a window of its own for a fixed number of frames, with a fixed display size, a
// fixed delta time, a fixed random seed and a fixed clock, then hashes the draw data of the final frame (vertices, indices,
// clip rects, texture ids) with FNV-1a, one hash per section. A second run feeds scripted mouse input to the legend and hashes
// every frame of each step. Two builds that print the same lines draw the same pixels: CI uses that to check that a change
// meant to move or extract code did not change what ImPlot3D draws.
//
// Usage: digest_implot3d [--frames N] [--verbose]   (--verbose prints the vertex count of each section to stderr)
// Output: one "<name> <hash>" line per section, "total <hash>", then the same for the scripted run ("script_legend_*").
// Warnings (a section taller than its window, a scripted step that did not do what it should) go to stderr.
//
// Build it with -DIMPLOT3D_BUILD_VERIFY_TOOLS=ON (see example/CMakeLists.txt). digest_time.c fixes the clock; the hashes are
// stable for one compiler, one ImGui version and one machine, and may differ between compilers, so compare like with like.
//
// The script only uses the public API and Dear ImGui, no ImPlot3D internals, so that it keeps working while the legend, the
// items and the ticks move to ImPlot: positions come from the plot rectangle and the style, the effects are checked on the
// draw data.

#include "imgui.h"
#include "imgui_internal.h"
#include "implot.h"
#include "implot3d.h"
#include "verify_common.h"
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//-----------------------------------------------------------------------------
// Demo sections
//-----------------------------------------------------------------------------

// A demo that the library under test does not have (a base without a newly added or with a renamed demo) is a null pointer
// here, not a link error. The functions are defined in implot3d_demo.cpp, which ShowDemoWindow below keeps linked in.
#if defined(__GNUC__)
#define DIGEST_WEAK __attribute__((weak))
#else
#define DIGEST_WEAK
#endif

#define DIGEST_DEMOS(X)                                                                                                    \
    X(DemoLinePlots) X(DemoScatterPlots) X(DemoTrianglePlots) X(DemoQuadPlots) X(DemoSurfacePlots) X(DemoMeshPlots)       \
    X(DemoImagePlots) X(DemoRealtimePlots) X(DemoPlotFlags) X(DemoOffsetAndStride) X(DemoLegendOptions)                   \
    X(DemoMarkersAndText) X(DemoNaNValues) X(Demo_PerIndexColors) X(DemoBoxScale) X(DemoBoxRotation) X(Demo_LogScale)    \
    X(Demo_SymmetricLogScale) X(DemoTickLabels) X(DemoAxisConstraints) X(DemoEqualAxes) X(DemoAutoFittingData)            \
    X(DemoMousePicking) X(DemoCustomStyles) X(DemoCustomRendering) X(DemoCustomOverlay) X(DemoCustomPerPointStyle)        \
    X(DemoConfig) X(DemoHelp)

namespace ImPlot3D {
#define DIGEST_DECLARE(name) void name() DIGEST_WEAK;
DIGEST_DEMOS(DIGEST_DECLARE)
#undef DIGEST_DECLARE
} // namespace ImPlot3D

static void ShowStyleEditorSection() { ImPlot3D::ShowStyleEditor(); }
static void ShowDemoWindowSection()  { ImPlot3D::ShowDemoWindow(); }
static void ShowMetricsSection()     { ImPlot3D::ShowMetricsWindow(); }

struct Section
{
    const char* Name;
    void (*Func)();
    const char* Window; // name of the window the section draws into (child windows are "<Window>/...")
    bool OwnWindow;     // the function opens its own window, so it is called outside of the wrapper window
};

static const Section Sections[] = {
#define DIGEST_ENTRY(name) { #name, ImPlot3D::name, #name, false },
    DIGEST_DEMOS(DIGEST_ENTRY)
#undef DIGEST_ENTRY
    { "ShowStyleEditor",   ShowStyleEditorSection, "ShowStyleEditor",   false },
    { "ShowDemoWindow",    ShowDemoWindowSection,  "ImPlot3D Demo",     true  },
    { "ShowMetricsWindow", ShowMetricsSection,     "Metrics (ImPlot3D)", true },
};
static const int SectionCount = (int)(sizeof(Sections) / sizeof(Sections[0]));

// Skipped demos: none. The ones that depend on the clock, on rand() or on the mouse are made repeatable instead: the clock is
// replaced by digest_time.c, ImGui::GetTime() only advances with the fixed delta time, srand() is called before every section,
// and the mouse is parked at a fixed point outside of every window.
//   - Line Plots, Per-Index Colors and Realtime Plots animate with ImGui::GetTime() or the delta time.
//   - Scatter Plots, Per-Index Colors, Equal Axes, Custom Rendering and Custom Overlay use rand().
//   - Realtime Plots samples the mouse position every frame: a finite position far from the window makes it add a point per
//     frame (with no mouse at all the plot would stay empty), and the same point is added on every run.
//   - Not covered: ShowAboutWindow (compiler and version text only) and the ImGui demo and style editor windows that the demo
//     window can open.

static const float WindowWidth  = 900.0f;
static const float WindowHeight = 3600.0f; // tall enough for the longest section, so that no section is clipped
static const ImGuiWindowFlags WindowFlags = ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar
                                          | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoFocusOnAppearing
                                          | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNav;

//-----------------------------------------------------------------------------
// Hashing
//-----------------------------------------------------------------------------

struct Fnv
{
    ImU64 State;
    Fnv() : State(14695981039346656037ULL) {}
    void Bytes(const void* data, size_t size)
    {
        const unsigned char* p = (const unsigned char*)data;
        for (size_t i = 0; i < size; ++i)
            State = (State ^ p[i]) * 1099511628211ULL;
    }
    void U32(ImU32 v)   { Bytes(&v, sizeof(v)); }
    void U64(ImU64 v)   { Bytes(&v, sizeof(v)); }
    void Float(float v) { Bytes(&v, sizeof(v)); }
};

static void HashDrawList(Fnv& h, const ImDrawList* list)
{
    h.U32((ImU32)list->VtxBuffer.Size);
    h.Bytes(list->VtxBuffer.Data, (size_t)list->VtxBuffer.Size * sizeof(ImDrawVert)); // pos, uv and col
    h.U32((ImU32)list->IdxBuffer.Size);
    h.Bytes(list->IdxBuffer.Data, (size_t)list->IdxBuffer.Size * sizeof(ImDrawIdx));
    h.U32((ImU32)list->CmdBuffer.Size);
    for (int i = 0; i < list->CmdBuffer.Size; ++i)
    {
        const ImDrawCmd& cmd = list->CmdBuffer[i];
        h.Float(cmd.ClipRect.x); h.Float(cmd.ClipRect.y); h.Float(cmd.ClipRect.z); h.Float(cmd.ClipRect.w);
#if IMGUI_VERSION_NUM >= 19200
        h.U64((ImU64)(intptr_t)cmd.GetTexID());
#else
        h.U64((ImU64)(intptr_t)cmd.TextureId);
#endif
        h.U32(cmd.VtxOffset);
        h.U32(cmd.IdxOffset);
        h.U32(cmd.ElemCount);
        h.U32(cmd.UserCallback != nullptr ? 1u : 0u); // the pointer itself changes between runs
    }
}

static void HashDrawData(Fnv& h, const ImDrawData* data)
{
    h.U32((ImU32)data->CmdListsCount);
    for (int i = 0; i < data->CmdListsCount; ++i)
        HashDrawList(h, data->CmdLists[i]);
}

static void PrintLine(const char* name, const Fnv& h)
{
    printf("%s %016llx\n", name, (unsigned long long)h.State);
}

//-----------------------------------------------------------------------------
// Frames
//-----------------------------------------------------------------------------

static void BeginFrame()
{
    ImGui::GetIO().DeltaTime = 1.0f / 60.0f;
    ImGui::NewFrame();
}

static void EndFrame()
{
    ImGui::Render();
    VerifyUpdateTextures();
}

// A finite position outside of every window, so that nothing is hovered but code that samples the mouse still gets a value.
static void ParkMouse()
{
    ImGui::GetIO().AddMousePosEvent(-1000.0f, -1000.0f);
}

static bool BeginSectionWindow(const char* name, float height)
{
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(WindowWidth, height), ImGuiCond_Always);
    return ImGui::Begin(name, nullptr, WindowFlags);
}

// The section a window belongs to, from its name: the section's own window, or one of its child windows.
static int SectionOfWindow(const char* window_name)
{
    for (int i = 0; i < SectionCount; ++i)
    {
        const size_t len = strlen(Sections[i].Window);
        if (strncmp(window_name, Sections[i].Window, len) == 0 && (window_name[len] == '\0' || window_name[len] == '/'))
            return i;
    }
    return -1;
}

//-----------------------------------------------------------------------------
// Demo digest
//-----------------------------------------------------------------------------

static void RunDemos(int frames, bool verbose)
{
    VerifyCreateContexts(WindowWidth, WindowHeight);

    for (int frame = 0; frame < frames; ++frame)
    {
        ParkMouse();
        BeginFrame();
        for (int i = 0; i < SectionCount; ++i)
        {
            const Section& section = Sections[i];
            if (section.Func == nullptr)
            {
                if (frame == 0)
                    fprintf(stderr, "warning: %s does not exist in this ImPlot3D\n", section.Name);
                continue;
            }
            srand(0);
            if (section.OwnWindow)
                section.Func();
            else if (BeginSectionWindow(section.Window, WindowHeight))
            {
                section.Func();
                if (frame == frames - 1 && ImGui::GetScrollMaxY() > 0.0f)
                    fprintf(stderr, "warning: %s is taller than its window, the part below is not drawn\n", section.Name);
                ImGui::End();
            }
            else
                ImGui::End();
        }
        EndFrame();
    }

    // Final frame: map each draw list to the section of the window that owns it.
    const ImDrawData* data = ImGui::GetDrawData();
    ImGuiContext& g = *ImGui::GetCurrentContext();
    Fnv per_section[SectionCount + 1];
    bool used[SectionCount + 1] = {};
    int vertices[SectionCount + 1] = {};
    Fnv total;
    total.U32((ImU32)data->CmdListsCount);
    for (int n = 0; n < data->CmdListsCount; ++n)
    {
        int section = SectionCount; // lists that belong to no section (popups, tooltips, foreground lists)
        for (int w = 0; w < g.Windows.Size; ++w)
        {
            if (g.Windows[w]->DrawList == data->CmdLists[n])
            {
                const int s = SectionOfWindow(g.Windows[w]->Name);
                if (s >= 0)
                    section = s;
                break;
            }
        }
        HashDrawList(per_section[section], data->CmdLists[n]);
        HashDrawList(total, data->CmdLists[n]);
        used[section] = true;
        vertices[section] += data->CmdLists[n]->VtxBuffer.Size;
    }
    for (int i = 0; i < SectionCount; ++i)
    {
        if (Sections[i].Func == nullptr)
            continue;
        PrintLine(Sections[i].Name, per_section[i]);
        if (verbose)
            fprintf(stderr, "%s: %d vertices\n", Sections[i].Name, vertices[i]);
        else if (vertices[i] == 0)
            fprintf(stderr, "warning: %s drew nothing\n", Sections[i].Name);
    }
    if (used[SectionCount])
        PrintLine("other", per_section[SectionCount]);
    PrintLine("total", total);

    VerifyDestroyContexts();
}

//-----------------------------------------------------------------------------
// Scripted legend input
//-----------------------------------------------------------------------------

// Two plots in one window: A has four items in a legend inside the plot (hover, click to hide, context menu), B has more entries
// than fit in its legend (scroll). Mouse positions come from the plot rectangles of the previous frame and the style, never from
// the legend itself.

static const float ScriptHeight = 700.0f;

struct ScriptState
{
    ImVec2 PlotPosA, PlotPosB;   // top-left corner of the plot rectangle (where the legend is anchored)
    ImVec2 PlotSizeB;
    ScriptState() {}
};

static void ScriptFrame(ScriptState& s)
{
    static float xs[100], ys[4][100], zs[4][100];
    static bool init = false;
    if (!init)
    {
        for (int i = 0; i < 100; ++i)
        {
            xs[i] = i / 99.0f;
            for (int k = 0; k < 4; ++k)
            {
                ys[k][i] = 0.2f * (float)(k + 1) * (1.0f + 0.5f * (float)((i * (k + 3)) % 17) / 17.0f);
                zs[k][i] = 0.25f * (float)(k + 1) * (1.0f + 0.5f * (float)((i * (k + 5)) % 13) / 13.0f);
            }
        }
        init = true;
    }

    BeginSectionWindow("script_legend", ScriptHeight);
    if (ImPlot3D::BeginPlot("Legend A", ImVec2(-1, 300)))
    {
        ImPlot3D::SetupLegend(ImPlot3DLocation_NorthWest);
        ImPlot3D::PlotLine("Alpha", xs, ys[0], zs[0], 100);
        ImPlot3D::PlotLine("Beta",  xs, ys[1], zs[1], 100);
        ImPlot3D::PlotLine("Gamma", xs, ys[2], zs[2], 100);
        ImPlot3D::PlotLine("Delta", xs, ys[3], zs[3], 100);
        s.PlotPosA = ImPlot3D::GetPlotRectPos();
        ImPlot3D::EndPlot();
    }
    if (ImPlot3D::BeginPlot("Legend B", ImVec2(-1, 240)))
    {
        ImPlot3D::SetupLegend(ImPlot3DLocation_NorthWest);
        char label[16];
        for (int i = 0; i < 20; ++i)
        {
            snprintf(label, sizeof(label), "Entry %02d", i);
            ImPlot3D::PlotDummy(label);
        }
        s.PlotPosB  = ImPlot3D::GetPlotRectPos();
        s.PlotSizeB = ImPlot3D::GetPlotRectSize();
        ImPlot3D::EndPlot();
    }
    ImGui::End();
}

// On the icon of the i-th entry of a vertical legend anchored at the top-left corner of the plot rectangle, not scrolled.
static ImVec2 LegendEntryPos(const ImVec2& plot_pos, int i)
{
    const ImPlot3DStyle& style = ImPlot3D::GetStyle();
    const float height = ImGui::GetTextLineHeight();
    return ImVec2(plot_pos.x + style.LegendPadding.x + style.LegendInnerPadding.x + 0.5f * height,
                  plot_pos.y + style.LegendPadding.y + style.LegendInnerPadding.y + ((float)i + 0.5f) * (height + style.LegendSpacing.y));
}

// On the legend background, between its top edge and the first entry: only there a right click opens the legend menu.
static ImVec2 LegendBackgroundPos(const ImVec2& plot_pos)
{
    const ImPlot3DStyle& style = ImPlot3D::GetStyle();
    return ImVec2(plot_pos.x + style.LegendPadding.x + 2.0f, plot_pos.y + style.LegendPadding.y + 0.5f * style.LegendInnerPadding.y);
}

// Where the "H" radio button of the legend context menu is, from the position of the popup window.
static bool LegendMenuHorizontalPos(ImVec2* pos)
{
    ImGuiContext& g = *ImGui::GetCurrentContext();
    if (g.OpenPopupStack.Size == 0 || g.OpenPopupStack[0].Window == nullptr)
        return false;
    const ImGuiStyle& style = ImGui::GetStyle();
    const float frame = ImGui::GetFrameHeight();
    const float y = style.WindowPadding.y + ImGui::GetTextLineHeight() + style.ItemSpacing.y // "Legend"
                  + 1.0f + style.ItemSpacing.y                                               // separator
                  + frame + style.ItemSpacing.y                                              // "Show"
                  + 0.5f * frame;                                                            // "H"
    const ImVec2 origin = g.OpenPopupStack[0].Window->Pos;
    *pos = ImVec2(origin.x + style.WindowPadding.x + 0.5f * frame, origin.y + y);
    return true;
}

struct ScriptStep
{
    const char* Name;
    int         Frames;
};

static const ScriptStep ScriptSteps[] = {
    { "idle",          10 },
    { "hover",          6 }, // hover "Beta": the item is highlighted
    { "click_hide",     6 }, // click it: the item is hidden
    { "hover_hidden",   6 }, // hover "Gamma" while "Beta" is hidden
    { "click_show",     6 }, // click "Beta" again: shown
    // Right-click the legend background (held for 0.4 s, a shorter click is a double-click candidate), click "H" in the legend
    // menu if it opened, click outside of the plots. The legend menu does not open today (the legend takes the right click away
    // from the plot, which then is not "held"), so these steps record that and no warning is given; when the legend moves to
    // ImPlot the lines are expected to change, and "H" then makes the legend horizontal.
    { "menu_open",     30 },
    { "menu_click",     6 },
    { "menu_close",     6 },
    { "scroll_hover",   6 }, // hover the legend of plot B
    { "scroll_down",    8 }, // wheel down: the legend scrolls
    { "scroll_up",      8 }, // wheel up
    { "hover_out",      6 }, // mouse away: nothing hovered
};
static const int ScriptStepCount = (int)(sizeof(ScriptSteps) / sizeof(ScriptSteps[0]));

static void ScriptWarn(const char* step, const char* what)
{
    fprintf(stderr, "warning: script_legend_%s: %s\n", step, what);
}

// Feeds the input of one frame of one step.
static void ScriptInput(int step, int frame, const ScriptState& s, ImVec2* menu_target)
{
    ImGuiIO& io = ImGui::GetIO();
    const ImVec2 background = LegendBackgroundPos(s.PlotPosA);
    const ImVec2 beta       = LegendEntryPos(s.PlotPosA, 1);
    const ImVec2 gamma      = LegendEntryPos(s.PlotPosA, 2);
    switch (step)
    {
    case 0: if (frame == 0) io.AddMousePosEvent(-FLT_MAX, -FLT_MAX); break;
    case 1: if (frame == 0) io.AddMousePosEvent(beta.x, beta.y); break;
    case 2: if (frame == 0) io.AddMouseButtonEvent(0, true); if (frame == 2) io.AddMouseButtonEvent(0, false); break;
    case 3: if (frame == 0) io.AddMousePosEvent(gamma.x, gamma.y); break;
    case 4: if (frame == 0) io.AddMousePosEvent(beta.x, beta.y);
            if (frame == 1) io.AddMouseButtonEvent(0, true);
            if (frame == 3) io.AddMouseButtonEvent(0, false); break;
    case 5: if (frame == 0) io.AddMousePosEvent(background.x, background.y);
            if (frame == 1) io.AddMouseButtonEvent(1, true);
            if (frame == 26) io.AddMouseButtonEvent(1, false); break;
    case 6: if (frame == 0 && LegendMenuHorizontalPos(menu_target)) io.AddMousePosEvent(menu_target->x, menu_target->y);
            if (frame == 1) io.AddMouseButtonEvent(0, true);
            if (frame == 3) io.AddMouseButtonEvent(0, false); break;
    case 7: if (frame == 0) io.AddMousePosEvent(WindowWidth - 10.0f, ScriptHeight - 10.0f); // window background, below both plots
            if (frame == 1) io.AddMouseButtonEvent(0, true);
            if (frame == 3) io.AddMouseButtonEvent(0, false); break;
    case 8: if (frame == 0)
            {
                const ImPlot3DStyle& style = ImPlot3D::GetStyle();
                io.AddMousePosEvent(s.PlotPosB.x + style.LegendPadding.x + style.LegendInnerPadding.x + 10.0f,
                                    s.PlotPosB.y + 0.5f * s.PlotSizeB.y);
            }
            break;
    case 9: if (frame == 0 || frame == 2) io.AddMouseWheelEvent(0.0f, -1.0f); break;
    case 10: if (frame == 0 || frame == 2) io.AddMouseWheelEvent(0.0f, 1.0f); break;
    case 11: if (frame == 0) io.AddMousePosEvent(-FLT_MAX, -FLT_MAX); break;
    default: break;
    }
}

static void RunLegendScript()
{
    VerifyCreateContexts(WindowWidth, ScriptHeight);
    ScriptState state;
    ImVec2 menu_target(0, 0);

    // Settle: the plot rectangles are only known after a few frames.
    for (int i = 0; i < 10; ++i)
    {
        ParkMouse();
        BeginFrame();
        ScriptFrame(state);
        EndFrame();
    }

    Fnv total;
    Fnv last[ScriptStepCount]; // hash of the last frame of each step, to check that a step changed something
    int vertices[ScriptStepCount] = {};
    for (int step = 0; step < ScriptStepCount; ++step)
    {
        Fnv h;
        for (int frame = 0; frame < ScriptSteps[step].Frames; ++frame)
        {
            ScriptInput(step, frame, state, &menu_target);
            BeginFrame();
            ScriptFrame(state);
            EndFrame();
            HashDrawData(h, ImGui::GetDrawData());
            if (frame == ScriptSteps[step].Frames - 1)
            {
                HashDrawData(last[step], ImGui::GetDrawData());
                for (int n = 0; n < ImGui::GetDrawData()->CmdListsCount; ++n)
                    vertices[step] += ImGui::GetDrawData()->CmdLists[n]->VtxBuffer.Size;
            }
        }

        const char* name = ScriptSteps[step].Name;
        if (step == 2 && vertices[2] >= vertices[1])             ScriptWarn(name, "the Beta item was not hidden (no fewer vertices)");
        if (step == 4 && vertices[4] != vertices[1])             ScriptWarn(name, "the Beta item is not shown again (vertex count differs)");
        if (step == 1 && last[1].State == last[0].State)         ScriptWarn(name, "hovering a legend entry changed nothing");
        if (step == 9 && last[9].State == last[8].State)         ScriptWarn(name, "the legend did not scroll");
        if (step == 10 && last[10].State != last[8].State)       ScriptWarn(name, "the legend did not scroll back");

        char line[64];
        snprintf(line, sizeof(line), "script_legend_%s", name);
        PrintLine(line, h);
        total.U64(h.State);
    }
    PrintLine("script_legend_total", total);

    VerifyDestroyContexts();
}

//-----------------------------------------------------------------------------

int main(int argc, char** argv)
{
    int frames = 120;
    bool verbose = false;
    for (int i = 1; i < argc; ++i)
    {
        if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc)
            frames = atoi(argv[++i]);
        else if (strcmp(argv[i], "--verbose") == 0)
            verbose = true;
        else
        {
            fprintf(stderr, "usage: %s [--frames N] [--verbose]\n", argv[0]);
            return 1;
        }
    }
    RunDemos(frames, verbose);
    RunLegendScript();
    return 0;
}
