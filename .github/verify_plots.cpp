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

int main() {
    VerifyCreateContexts(900, 800);
    CheckItems();
    CheckSurfaceColors();
    CheckOutsideLegend();
    CheckLegendMenu();
    CheckPopup();
    VerifyDestroyContexts();
}
