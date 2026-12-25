// Headless draw-data test. Build with -DIMPLOT3D_BUILD_VERIFY_TOOLS=ON in example/.
#include "implot3d_internal.h"
#include <stdio.h>

// Test the reservation arithmetic without allocating multi-gigabyte buffers.
static bool CheckCapacity() {
    const int idx = INT_MAX - 120;
    const int vtx = INT_MAX - 80;
    return ImDrawList3D::CanReserve(idx, vtx, 2, 60, 40) &&      // Exact fit
           !ImDrawList3D::CanReserve(idx + 1, vtx, 2, 60, 40) && // Only indices overflow
           !ImDrawList3D::CanReserve(idx, vtx + 1, 2, 60, 40) && // Only vertices overflow
           !ImDrawList3D::CanReserve(0, 0, 60000000, 60, 40);    // Circle outlines
}

static bool CheckSurface(int nx, int ny, bool offsets, bool legend, bool pad) {
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = ImVec2(1000, 1000);
#if IMGUI_VERSION_NUM >= 19200
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
#else
    io.Fonts->Build();
#endif
    if (offsets)
        io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGui::Begin("window");

    const int cells = (nx - 1) * (ny - 1);
    const bool limited = sizeof(ImDrawIdx) == 2 && !offsets;
    const bool draw = !limited || (4 * cells < 65536 && !pad);
    const int flags = ImPlot3DFlags_NoTitle | ImPlot3DFlags_NoMouseText | (legend ? 0 : ImPlot3DFlags_NoLegend);
    if (!ImPlot3D::BeginPlot("plot", ImVec2(500, 500), flags))
        return false;
    ImPlot3D::SetupAxesLimits(0, 1, 0, 1, 0, 1);
    ImVector<float> xs, ys, zs;
    xs.resize(nx * ny);
    ys.resize(nx * ny);
    zs.resize(nx * ny);
    for (int i = 0; i < nx * ny; ++i) {
        xs[i] = (i % nx) / float(nx - 1);
        ys[i] = (i / nx) / float(ny - 1);
        zs[i] = nx == 300 ? 0.5f + 0.3f * sinf(6 * xs[i]) * cosf(6 * ys[i]) : 0.5f;
    }
    ImPlot3DSpec spec;
    spec.Flags = ImPlot3DSurfaceFlags_NoLines | ImPlot3DSurfaceFlags_NoMarkers;
    ImPlot3D::PlotSurface("surface", xs.Data, ys.Data, zs.Data, nx, ny, 0, 0, spec);

    // Each cell emits (0,1,2), (0,2,3). Tag the four vertices so we can identify each
    // original triangle after sorting, even when two chunks share a cell.
    ImDrawList3D& surface = ImPlot3D::GetCurrentPlot()->DrawList;
    if (surface.VtxBuffer.Size != 4 * cells || surface.ZBuffer.Size != 2 * cells)
        return false;
    for (int i = 0; i < surface.VtxBuffer.Size; ++i)
        surface.VtxBuffer[i].col = (ImU32)i | IM_COL32_A_MASK;
    ImVector<double> depth = surface.ZBuffer;

    ImDrawList* list = ImGui::GetWindowDrawList();
    // Leave room for the geometry and fewer than nine more vertices for the legend.
    while (pad && list->VtxBuffer.Size + 4 * cells < 65528)
        list->AddRectFilled(ImVec2(50, 50), ImVec2(52, 52), IM_COL32_WHITE);
    const int before = list->VtxBuffer.Size;
    const int first = list->IdxBuffer.Size;
    ImPlot3D::EndPlot();
    const int last = first + (draw ? 6 * cells : 0);
    const int overlay = list->IdxBuffer.Size - last;
    printf("%dx%d offsets=%d padded=%d vertices=%d expected triangles=%d overlay indices=%d\n", nx, ny, offsets, pad, list->VtxBuffer.Size,
           (last - first) / 3, overlay);
    if (legend ? overlay <= 0 || overlay >= 1000 : overlay != 0)
        return false;
    if (!draw && !legend && list->VtxBuffer.Size != before)
        return false;
    if (list->_IdxWritePtr != list->IdxBuffer.Data + list->IdxBuffer.Size || (sizeof(ImDrawIdx) == 2 && list->_VtxCurrentIdx >= 65536))
        return false;
    ImGui::End();
    ImGui::Render();

    ImVector<bool> seen;
    seen.resize(depth.Size, false);
    double previous = -DBL_MAX;
    int count = 0;
    for (const ImDrawCmd& cmd : list->CmdBuffer) {
        if (cmd.IdxOffset != (unsigned int)count || cmd.ElemCount % 3 || cmd.IdxOffset + cmd.ElemCount > (unsigned int)list->IdxBuffer.Size ||
            (!offsets && cmd.VtxOffset != 0))
            return false;
        for (unsigned int i = 0; i < cmd.ElemCount; i += 3, count += 3) {
            ImU32 tag[3];
            for (int k = 0; k < 3; ++k) {
                unsigned int v = cmd.VtxOffset + list->IdxBuffer[count + k];
                if (v >= (unsigned int)list->VtxBuffer.Size)
                    return false;
                tag[k] = list->VtxBuffer[v].col & ~IM_COL32_A_MASK;
                // With no offsets the legend vertices precede the surface in memory but follow it in draw order.
                if (limited && draw && count >= first && (v >= (unsigned int)(list->VtxBuffer.Size - 4 * cells)) != (count < last))
                    return false;
            }
            if (count < first || count >= last)
                continue;
            if (tag[0] >= (ImU32)(4 * cells) || tag[0] % 4 || (tag[1] != tag[0] + 1 && tag[1] != tag[0] + 2) || tag[2] != tag[1] + 1)
                return false;
            const int tri = (int)(tag[0] / 2 + (tag[1] - tag[0] - 1));
            if (seen[tri] || depth[tri] < previous)
                return false;
            seen[tri] = true;
            previous = depth[tri];
        }
    }
    return count == list->IdxBuffer.Size;
}

int main() {
    IMGUI_CHECKVERSION();
    if (!CheckCapacity()) {
        fprintf(stderr, "Invalid primitive reservation limit\n");
        return 1;
    }
    const struct {
        int nx, ny;
        bool legend, pad;
    } cases[] = {
        {129, 129, false, false}, // Exactly 65,536 vertices
        {300, 300, false, false}, // Several chunks
        {123, 132, true, false},  // Surface and legend both fit
        {123, 132, true, true},   // Surface fits alone but leaves too little space for the legend
    };
    for (int offsets = 0; offsets < 2; ++offsets) {
        for (const auto& test : cases) {
            ImGui::CreateContext();
            ImPlot3D::CreateContext();
            bool ok = CheckSurface(test.nx, test.ny, offsets != 0, test.legend, test.pad);
            ImPlot3D::DestroyContext();
            ImGui::DestroyContext();
            if (!ok) {
                fprintf(stderr, "Failed %dx%d offsets=%d padded=%d\n", test.nx, test.ny, offsets, test.pad);
                return 1;
            }
        }
    }
    return 0;
}
