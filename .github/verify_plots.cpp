// Headless regressions for the plot state shared with ImPlot.
#include "verify_common.h"
#include "implot3d_internal.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "line %d: %s\n", __LINE__, #expr); exit(1); } } while (0)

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

int main() {
    VerifyCreateContexts(900, 800);
    CheckItems();
    CheckPopup();
    VerifyDestroyContexts();
}
