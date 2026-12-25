// Headless regressions for the plot state shared with ImPlot.
#include "implot3d_internal.h"
#include "verify_common.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(expr)                                                                                                                                  \
    do {                                                                                                                                             \
        if (!(expr)) {                                                                                                                               \
            fprintf(stderr, "line %d: %s\n", __LINE__, #expr);                                                                                       \
            exit(1);                                                                                                                                 \
        }                                                                                                                                            \
    } while (0)

static void BeginFrame() {
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(900, 800));
    ImGui::Begin("window");
}

static void EndFrame() {
    ImGui::End();
    ImGui::Render();
    VerifyUpdateTextures();
}

static void CheckReset(int depth) {
    CHECK(ImGui::GetCurrentWindow()->IDStack.Size == depth);
    CHECK(!GImPlot->CurrentItems && !GImPlot->CurrentItem && !GImPlot->PreviousItem);
    CHECK(!GImPlot->NextItemData.HasHidden);
    CHECK(!ImPlot3D::GetCurrentPlot());
}

static void CheckItems() {
    BeginFrame();
    const int depth = ImGui::GetCurrentWindow()->IDStack.Size;
    CHECK(ImPlot3D::BeginPlot("first", ImVec2(350, 180)));
    ImPlot::HideNextItem(true, ImPlotCond_Always);
    ImPlot3D::PlotDummy("item");
    CHECK(ImPlot::IsItemHidden("item") && GImPlot->PreviousItem == ImPlot::GetItem("item"));
    ImPlot::HideNextItem(true, ImPlotCond_Always);
    ImPlot3D::EndPlot();
    CheckReset(depth);
    ImPlot3D::BustPlotCache();
    CheckReset(depth);
    CHECK(ImPlot::GetLastItemColor().w == 0);
    CHECK(ImPlot::BeginPlot("2D", ImVec2(350, 180)));
    ImPlot::PlotDummy("item");
    CHECK(!ImPlot::IsItemHidden("item"));
    ImPlot::EndPlot();

    ImPlot::HideNextItem(true, ImPlotCond_Always);
    ImGui::PushClipRect(ImVec2(0, 0), ImVec2(1, 1), true);
    CHECK(!ImPlot3D::BeginPlot("clipped", ImVec2(350, 180)));
    ImGui::PopClipRect();
    CheckReset(depth);
    ImPlot::HideNextItem(true, ImPlotCond_Always);
    ImGui::GetCurrentWindow()->SkipItems = true;
    CHECK(!ImPlot3D::BeginPlot("skipped"));
    ImGui::GetCurrentWindow()->SkipItems = false;
    CheckReset(depth);
    EndFrame();
}

static void CheckPopup() {
    for (int frame = 0; frame < 3; ++frame) {
        BeginFrame();
        ImGuiID ids[2];
        for (int i = 0; i < 2; ++i) {
            CHECK(ImPlot3D::BeginPlot(i ? "B" : "A", ImVec2(350, 180)));
            ImPlot3D::PlotDummy("same label");
            ids[i] = ImPlot::GetItem("same label")->ID;
            if (i && frame == 0)
                ImGui::OpenPopup("##LegendContext");
            ImPlot3D::EndPlot();
        }
        CHECK(ids[0] != ids[1]);
        CHECK(GImGui->OpenPopupStack.Size == 1 && GImGui->OpenPopupStack[0].Window->BeginCount == 1);
        EndFrame();
    }
}

static void CheckSurfaceColors() {
    BeginFrame();
    CHECK(ImPlot3D::BeginPlot("grid", ImVec2(400, 300), ImPlot3DFlags_CanvasOnly));
    float x[9], y[9], z[9] = {};
    for (int i = 0; i < 9; ++i) {
        x[i] = (i % 3) * 0.5f;
        y[i] = (i / 3) * 0.5f;
    }
    ImU32 colors[12];
    for (int i = 0; i < 12; ++i)
        colors[i] = IM_COL32(i, 100, 200, 255);
    ImPlotSpec spec;
    spec.LineColors = colors;
    spec.Flags = ImPlot3DSurfaceFlags_NoFill | ImPlot3DSurfaceFlags_NoMarkers;
    ImPlot3D::PlotSurface("edges", x, y, z, 3, 3, 0, 0, spec);
    const ImVector<ImDrawVert>& vertices = ImPlot3D::GetCurrentPlot()->DrawList.VtxBuffer;
    CHECK(vertices.Size == 12 * 4);
    for (int i = 0; i < 12; ++i) {
        CHECK(vertices[4 * i].col == colors[i]);
        const int start = i < 6 ? i / 2 * 3 + i % 2 : (i - 6) / 2 + i % 2 * 3;
        const ImVec2 a = ImPlot3D::PlotToPixels(ImPlot3DPoint(x[start], y[start], 0));
        const ImVec2 p = vertices[4 * i].pos, q = vertices[4 * i + 3].pos;
        CHECK(fabsf((p.x + q.x) / 2 - a.x) < 0.001f && fabsf((p.y + q.y) / 2 - a.y) < 0.001f);
    }
    ImPlot3D::EndPlot();
    EndFrame();
}

static void CheckLegendMenu() {
    for (int i = 0; i < 2; ++i) {
        BeginFrame();
        CHECK(ImPlot3D::BeginPlot("menus", ImVec2(350, 240)));
        ImPlot3D::SetupLegend(ImPlotLocation_North, i ? ImPlotLegendFlags_NoMenus : 0);
        ImPlot3D::PlotDummy("entry");
        if (!i)
            ImGui::OpenPopup("##PlotContext");
        ImPlot3D::EndPlot();
        CHECK(GImGui->OpenPopupStack.Size == 1);
        ImGuiWindow* menu = GImGui->OpenPopupStack[0].Window;
        CHECK(GImGui->MenusIdSubmittedThisFrame.contains(menu->GetID("Settings")));
        CHECK(GImGui->MenusIdSubmittedThisFrame.contains(menu->GetID("Legend")) == (i == 0));
        EndFrame();
    }
}

static void CheckOutsideLegend() {
    for (int frame = 0; frame < 6; ++frame) {
        if (frame == 4)
            ImGui::GetIO().AddMouseWheelEvent(0, -1);
        BeginFrame();
        CHECK(ImPlot3D::BeginPlot("outside", ImVec2(-1, 240)));
        ImPlot3DPlot* plot = ImPlot3D::GetCurrentPlot();
        ImPlot3D::SetupLegend(ImPlotLocation_North, ImPlotLegendFlags_Outside);
        for (int i = 0; i < 20; ++i) {
            char label[32];
            snprintf(label, sizeof(label), "Entry %d", i);
            ImPlot3D::PlotDummy(label);
        }
        ImPlot3D::EndPlot();
        const ImPlotLegend& legend = plot->Items.Legend;
        CHECK(plot->PlotRect.GetHeight() > 0);
        if (frame > 0) {
            CHECK(legend.RectClamped.Max.y <= plot->CanvasRect.Min.y);
            const ImVec2 center = legend.RectClamped.GetCenter();
            ImGui::GetIO().AddMousePosEvent(center.x, center.y);
        }
        if (frame == 5)
            CHECK(legend.Scroll.y < 0);
        EndFrame();
    }
}

static void CheckAxes() {
    BeginFrame();
    CHECK(ImPlot3D::BeginPlot("scale", ImVec2(-1, 240)));
    ImPlot3D::SetupAxesLimits(1, 100, 0, 10, 0, 20);
    ImPlot3D::SetupAxisScale(ImAxis3D_X, ImPlotScale_Log10);
    ImPlot3D::SetupAxisLimitsConstraints(ImAxis3D_Y, 2, 8);
    ImPlot3D::SetupAxisZoomConstraints(ImAxis3D_Z, 1, 10);
    ImPlot3D::PlotDummy("item");
    const ImPlot3DAxis* axes = ImPlot3D::GetCurrentPlot()->Axes;
    CHECK(fabs(axes[0].PlotToNDC(10) - 0.5) < 1e-9);
    CHECK(axes[1].Range.Min == 2 && axes[1].Range.Max == 8);
    CHECK(axes[2].Range.Size() == 10);
    ImPlot3D::EndPlot();
    EndFrame();
}

static void CheckConstrainedAxes() {
    BeginFrame();
    CHECK(ImPlot3D::BeginPlot("disjoint", ImVec2(-1, 240)));
    ImPlot3D::SetupAxesLimits(50, 60, 0, 10, 29, 32);
    ImPlot3D::SetupAxisScale(ImAxis3D_X, ImPlotScale_Log10);
    for (int i = 0; i < 3; ++i)
        ImPlot3D::SetupAxisLimitsConstraints(i, 20, 30);
    ImPlot3D::SetupAxisZoomConstraints(ImAxis3D_Z, 4, 8);
    ImPlot3D::PlotDummy("item");
    const ImPlot3DAxis* axes = ImPlot3D::GetCurrentPlot()->Axes;
    for (int i = 0; i < 3; ++i) {
        const ImPlot3DAxis& axis = axes[i];
        CHECK(axis.Range.Min >= 20 && axis.Range.Max <= 30 && axis.Range.Size() > 0);
        CHECK(axis.ScaledRange.Size() > 0 && !ImNanOrInf(axis.ScaledRange.Size()));
        CHECK(axis.PlotToNDC(axis.Range.Min) == 0 && axis.PlotToNDC(axis.Range.Max) == 1);
        CHECK(!ImNanOrInf(axis.NDCToPlot(0.5)));
    }
    CHECK(axes[2].Range.Size() == 4);
    ImPlot3D::EndPlot();
    EndFrame();

    ImPlot3DAxis axis;
    axis.ConstraintRange = ImPlot3DRange(20, nextafter(20.0, HUGE_VAL));
    axis.SetRange(30, 30);
    CHECK(axis.Range.Min == 20 && axis.Range.Max == axis.ConstraintRange.Max);
    axis.SetRange(10, 10);
    CHECK(axis.Range.Min == 20 && axis.Range.Max == axis.ConstraintRange.Max);
    axis.TransformForward = ImPlot::TransformForward_Log10;
    axis.TransformInverse = ImPlot::TransformInverse_Log10;
    axis.UpdateTransformCache();
    CHECK(axis.PlotToNDC(axis.Range.Min) == 0 && axis.PlotToNDC(axis.Range.Max) == 1);
    CHECK(!ImNanOrInf(axis.NDCToPlot(0.5)));
    axis.ConstraintZoom.Min = 4;
    axis.SetRange(0, 10);
    CHECK(axis.Range.Min == 20 && axis.Range.Max == axis.ConstraintRange.Max);
}

static void CheckZoom() {
    const float old_rate = ImPlot::GetInputMap().ZoomRate;
    double previous = 10;
    for (int frame = 0; frame < 7; ++frame) {
        ImGui::GetIO().AddMousePosEvent(150, 150);
        if (frame == 3 || frame == 5) {
            ImPlot::GetInputMap().ZoomRate = frame == 3 ? 1.0f : 0.25f;
            ImGui::GetIO().AddMouseWheelEvent(0, frame == 3 ? 1 : 4);
        }
        BeginFrame();
        CHECK(ImPlot3D::BeginPlot("zoom", ImVec2(-1, 240), ImPlot3DFlags_CanvasOnly));
        ImPlot3D::SetupAxesLimits(10, 20, 10, 20, 10, 20);
        ImPlot3D::PlotDummy("item");
        const ImPlot3DAxis& axis = ImPlot3D::GetCurrentPlot()->Axes[0];
        CHECK(axis.Range.Size() > 0 && !ImNanOrInf(axis.PlotToNDC(15)));
        if (frame == 3 || frame == 5)
            CHECK(axis.Range.Size() < previous);
        previous = axis.Range.Size();
        ImPlot3D::EndPlot();
        EndFrame();
    }
    ImPlot::GetInputMap().ZoomRate = old_rate;
}

#ifdef IMPLOT3D_VERIFY_PAIRED_LEGEND
// The published pin still assumes an active 2D plot in both legend helpers.
static void CheckLegendInteraction() {
    ImGuiIO& io = ImGui::GetIO();
    bool popup_opened = false;
    for (int frame = 0; frame < 10; ++frame) {
        if (frame == 5 || frame == 7)
            io.AddMouseButtonEvent(ImGuiMouseButton_Right, frame == 5);
        BeginFrame();
        CHECK(ImPlot3D::BeginPlot("paired", ImVec2(500, 400)));
        ImPlot3DPlot* plot = ImPlot3D::GetCurrentPlot();
        ImPlot3D::PlotDummy("entry");
        const bool hovered = ImPlot::IsLegendEntryHovered("entry");
        if (frame == 5)
            CHECK(hovered);
        if (ImPlot::BeginLegendPopup("entry")) {
            CHECK(frame >= 7);
            popup_opened = true;
            ImGui::Text("Entry options");
            ImPlot::EndLegendPopup();
        }
        ImPlot3D::EndPlot();
        const ImVec2 center = plot->Items.Legend.Rect.GetCenter();
        io.AddMousePosEvent(center.x, center.y);
        EndFrame();
    }
    CHECK(popup_opened);
}
#endif

int main() {
    VerifyCreateContexts(900, 800);
    CheckItems();
    CheckSurfaceColors();
    CheckAxes();
    CheckConstrainedAxes();
    CheckZoom();
    CheckOutsideLegend();
    CheckLegendMenu();
    CheckPopup();
    VerifyDestroyContexts();
#ifdef IMPLOT3D_VERIFY_PAIRED_LEGEND
    VerifyCreateContexts(900, 800);
    CheckLegendInteraction();
    VerifyDestroyContexts();
#endif
}
