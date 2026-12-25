// Checks that ImPlot3D draws a surface with more vertices than a 16-bit index can address (300 x 300 = 90000) correctly.
//
// It plots the surface headless, then walks the draw data like a renderer does (vertex = VtxBuffer[cmd.VtxOffset + index])
// and checks that every index is inside the vertex buffer, that every grid cell was drawn as two triangles (at least that
// many triangles), and that almost no triangle is stretched across the plot (what a wrapped index looks like). Prints "ok" and exits 0, or the failure and exits 1.
// With 32-bit ImDrawIdx there is a single chunk and the same checks hold.
//
// Build it with -DIMPLOT3D_BUILD_VERIFY_TOOLS=ON (see example/CMakeLists.txt).

#include "imgui.h"
#include "implot.h"
#include "implot3d.h"
#include "verify_common.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static bool CheckSurface(int N, bool offsets)
{
    VerifyCreateContexts(1000.0f, 1000.0f);
    ImGuiIO& io = ImGui::GetIO();
    if (!offsets)
        io.BackendFlags &= ~ImGuiBackendFlags_RendererHasVtxOffset;
    const bool reject = !offsets && sizeof(ImDrawIdx) == 2;

    float* xs = (float*)malloc(sizeof(float) * N * N);
    float* ys = (float*)malloc(sizeof(float) * N * N);
    float* zs = (float*)malloc(sizeof(float) * N * N);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
        {
            xs[i * N + j] = (float)j / (N - 1);
            ys[i * N + j] = (float)i / (N - 1);
            zs[i * N + j] = N == 129 ? 0.5f : 0.3f * sinf(6.0f * xs[i * N + j]) * cosf(6.0f * ys[i * N + j]);
        }

    for (int frame = 0; frame < 3; ++frame) // the first frames fit the axes to the data, and quads outside the range are culled
    {
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(1000, 1000));
    ImGui::Begin("w", nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav);
    if (ImPlot3D::BeginPlot("p", ImVec2(-1, -1), N == 129 ? ImPlot3DFlags_CanvasOnly : ImPlot3DFlags_NoLegend))
    {
        ImPlot3D::PlotSurface("s", xs, ys, zs, N, N, 0.0, 0.0, ImPlotSpec(ImPlotProp_Flags, ImPlot3DSurfaceFlags_NoLines | ImPlot3DSurfaceFlags_NoMarkers));
        ImDrawList* list = ImGui::GetWindowDrawList();
        const int before = list->IdxBuffer.Size;
        ImPlot3D::EndPlot();
        if ((N == 129 && list->IdxBuffer.Size - before != (reject ? 0 : 128 * 128 * 6)) || list->_IdxWritePtr != list->IdxBuffer.Data + list->IdxBuffer.Size ||
            (sizeof(ImDrawIdx) == 2 && list->_VtxCurrentIdx >= 65536))
        {
            fprintf(stderr, "invalid draw list for %d x %d (offsets %d)\n", N, N, offsets);
            return false;
        }
    }
    ImGui::End();
    ImGui::EndFrame();
    ImGui::Render();
    if (frame < 2)
        VerifyUpdateTextures();
    }

    int tris = 0, bad_index = 0, stretched = 0, cmds = 0, max_cmd_idx = 0;
    const ImDrawData* data = ImGui::GetDrawData();
    for (int l = 0; l < data->CmdListsCount; ++l)
    {
        const ImDrawList* list = data->CmdLists[l];
        for (int c = 0; c < list->CmdBuffer.Size; ++c)
        {
            const ImDrawCmd& cmd = list->CmdBuffer[c];
            if (N != 129 && cmd.ElemCount < 3 * 1000) // the surface commands are large; skip small plot decoration
                continue;
            cmds++;
            for (unsigned int e = 0; e + 2 < cmd.ElemCount; e += 3)
            {
                ImVec2 p[3];
                bool ok = true;
                for (int k = 0; k < 3; ++k)
                {
                    int idx = list->IdxBuffer[cmd.IdxOffset + e + k];
                    if (idx > max_cmd_idx) max_cmd_idx = idx;
                    int v = (int)cmd.VtxOffset + idx;
                    if (v >= list->VtxBuffer.Size) { ok = false; break; }
                    p[k] = list->VtxBuffer[v].pos;
                }
                tris++;
                if (!ok) { bad_index++; continue; }
                for (int k = 0; k < 3; ++k)
                {
                    float dx = p[k].x - p[(k + 1) % 3].x, dy = p[k].y - p[(k + 1) % 3].y;
                    if (dx * dx + dy * dy > 60.0f * 60.0f) { stretched++; break; }
                }
            }
        }
    }
    const int expected = reject ? 0 : (N - 1) * (N - 1) * 2;
    printf("commands %d, triangles %d (at least %d), max index %d, out of range %d, stretched %d\n", cmds, tris, expected,
           max_cmd_idx, bad_index, stretched);
    // The plot box and axes add a few triangles of their own (some long), so allow them: a wrapped index stretches far more.
    const bool pass = bad_index == 0 && (reject ? tris < 1000 : (tris >= expected && stretched * 50 < tris));
    puts(pass ? "ok" : "FAIL");
    VerifyDestroyContexts();
    free(xs); free(ys); free(zs);
    return pass;
}

// Leave room for the surface but only a few more vertices for the legend.
// Also exercise the case where both fit, with the same renderer and geometry.
static bool CheckLegendBudget(bool enough_space)
{
    VerifyCreateContexts(1000, 1000);
    ImGui::GetIO().BackendFlags &= ~ImGuiBackendFlags_RendererHasVtxOffset;
    const int nx = 123, ny = 132;
    static float xs[nx * ny], ys[nx * ny], zs[nx * ny];
    for (int i = 0; i < nx * ny; ++i)
    {
        xs[i] = (i % nx) / float(nx - 1);
        ys[i] = (i / nx) / float(ny - 1);
        zs[i] = 0.5f;
    }

    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(1000, 1000));
    ImGui::Begin("w");
    if (!ImPlot3D::BeginPlot("p", ImVec2(500, 500), ImPlot3DFlags_NoTitle | ImPlot3DFlags_NoMouseText))
        return false;
    ImPlot3D::PlotSurface("s", xs, ys, zs, nx, ny, 0, 0, ImPlotSpec(ImPlotProp_Flags, ImPlot3DSurfaceFlags_NoLines | ImPlot3DSurfaceFlags_NoMarkers));
    ImDrawList* list = ImGui::GetWindowDrawList();
    const int cells = (nx - 1) * (ny - 1);
    // Pad with quads so the test is independent of window decoration and tick counts.
    while (!enough_space && list->VtxBuffer.Size + 4 * cells < 65528)
        list->AddRectFilled(ImVec2(50, 50), ImVec2(52, 52), IM_COL32_WHITE);
    const int before = list->VtxBuffer.Size;
    const int before_idx = list->IdxBuffer.Size;
    ImPlot3D::EndPlot();
    const bool draw = enough_space || sizeof(ImDrawIdx) != 2;
    const int decoration = list->VtxBuffer.Size - before - (draw ? 4 * cells : 0);
    printf("surface with legend: before %d, surface %d, final %d\n", before, 4 * cells, list->VtxBuffer.Size);
    if (decoration <= 0 || decoration >= 1000 || (sizeof(ImDrawIdx) == 2 && list->_VtxCurrentIdx >= 65536))
        return false;
    // Geometry must precede the legend in draw order even when its vertices were appended last.
    if (draw && sizeof(ImDrawIdx) == 2 && (list->IdxBuffer[before_idx] < before + decoration || list->IdxBuffer.back() >= before + decoration))
        return false;
    ImGui::End();
    ImGui::Render();
    unsigned int count = 0;
    for (const ImDrawCmd& cmd : list->CmdBuffer)
    {
        if (cmd.IdxOffset != count || cmd.VtxOffset != 0 || cmd.IdxOffset + cmd.ElemCount > (unsigned int)list->IdxBuffer.Size)
            return false;
        for (unsigned int i = 0; i < cmd.ElemCount; ++i)
            if (list->IdxBuffer[cmd.IdxOffset + i] >= list->VtxBuffer.Size)
                return false;
        count += cmd.ElemCount;
    }
    const bool pass = count == (unsigned int)list->IdxBuffer.Size;
    VerifyDestroyContexts();
    return pass;
}

int main()
{
    return CheckLegendBudget(false) && CheckLegendBudget(true) && CheckSurface(129, true) && CheckSurface(129, false) && CheckSurface(300, true) ? 0 : 1;
}
