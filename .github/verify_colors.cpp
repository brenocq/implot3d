// Exercise the documented migration using only public headers.
#include "verify_common.h"
#include <stdio.h>

int main() {
    VerifyCreateContexts(900, 800);
    const ImVec4 bg = ImPlot3D::GetStyleColorVec4(ImPlotCol_PlotBg);
    if (bg.w < 0 || ImPlot3D::GetStyleColorU32(ImPlotCol_PlotBg) != ImGui::ColorConvertFloat4ToU32(bg))
        return 1;
    ImU32 initial = 0, current = 0;
    bool changed = false;
    ImVec2 target;
    for (int frame = 0; frame < 12; ++frame) {
        ImGuiIO& io = ImGui::GetIO();
        io.AddMousePosEvent(target.x, target.y);
        if (frame == 3 || frame == 8)
            io.AddMouseButtonEvent(0, true);
        if (frame == 4 || frame == 9)
            io.AddMouseButtonEvent(0, false);
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(900, 800));
        ImGui::Begin("Colors");
        if (ImPlot::ShowColormapSelector("Palette")) {
            ImPlot3D::BustItemCache();
            changed = true;
        }
        // Click the combo, then the second palette in the drop-down.
        target = ImGui::GetItemRectMin();
        target.x += 20;
        target.y = ImGui::GetItemRectMax().y + (frame < 5 ? -0.5f : 1.5f) * ImGui::GetTextLineHeightWithSpacing();
        if (ImPlot3D::BeginPlot("auto", ImVec2(350, 240))) {
            ImPlot3D::PlotDummy("entry");
            current = ImGui::ColorConvertFloat4ToU32(ImPlot::GetLastItemColor());
            if (frame == 0)
                initial = current;
            ImPlot3D::EndPlot();
        }
        ImGui::End();
        ImGui::Render();
        VerifyUpdateTextures();
    }
    printf("selector changed %d, colors %08x to %08x\n", changed, initial, current);
    const ImU32 expected = ImGui::ColorConvertFloat4ToU32(ImPlot::GetColormapColor(0));
    VerifyDestroyContexts();
    return changed && initial != current && current == expected ? 0 : 1;
}
