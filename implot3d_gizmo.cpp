#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include "implot3d.h"
#include "implot3d_internal.h"

namespace ImPlot3D {

static ImRect ScaleBox(const ImVec2& point) {
    const ImVec2 half_size(5.0f, 5.0f);
    return ImRect(point - half_size, point + half_size);
}

static void DrawScaleBox(ImDrawList* draw_list, const ImVec2& point, ImU32 color) {
    const ImRect box = ScaleBox(point);
    draw_list->AddRectFilled(box.Min, box.Max, color, 1.5f);
}

// Intersect the cursor ray with the plane through the pivot, not the plot box face.
static bool RingDirection(const ImVec2& mouse, const ImPlot3DPoint& pivot, const ImPlot3DPoint& normal, ImPlot3DPoint& direction) {
    const ImPlot3DRay ray = PixelsToPlotRay(mouse);
    const double denominator = ray.Direction.Dot(normal);
    if (ImAbs(denominator) < 1e-8)
        return false;
    const double t = (pivot - ray.Origin).Dot(normal) / denominator;
    const ImPlot3DPoint radial = ray.Origin + ray.Direction * t - pivot;
    if (t < 0.0 || !(radial.Length() > 1e-8))
        return false;
    direction = radial.Normalized();
    return !direction.IsNaN();
}

static const int RingSegments = 64;

struct GizmoRing {
    ImVec2 Points[RingSegments];
    bool Visible = false;
};

bool PlotGizmo(const char* label_id, float* translation, float* rotation, float* scale, ImPlot3DGizmoFlags flags) {
    bool changed = false;

    ImPlot3DContext& gp = *GImPlot3D;

    IM_ASSERT_USER_ERROR(gp.CurrentPlot != nullptr, "PlotGizmo() needs to be called between BeginPlot() and EndPlot()!");

    ImPlot3DPlot& plot = *gp.CurrentPlot;

    SetupLock();

    const ImGuiID id = ImGui::GetID(label_id);
    const ImVec2 mouse_pos = ImGui::GetMousePos();
    ImPlot3DGizmoFlags operations = flags & (ImPlot3DGizmoFlags_Translate | ImPlot3DGizmoFlags_Rotate | ImPlot3DGizmoFlags_Scale);
    if (operations == 0)
        operations = ImPlot3DGizmoFlags_Translate;
    const bool translate = ImHasFlag(operations, ImPlot3DGizmoFlags_Translate);
    const bool scaling = ImHasFlag(operations, ImPlot3DGizmoFlags_Scale);
    const bool rotate = ImHasFlag(flags, ImPlot3DGizmoFlags_Rotate);
    const bool local = ImHasFlag(flags, ImPlot3DGizmoFlags_Local);
    IM_ASSERT_USER_ERROR(translation && (!(rotate || local) || rotation), "Rotate and Local require a rotation quaternion.");
    IM_ASSERT_USER_ERROR(!scaling || scale, "Scale requires three scale factors.");
    if (!translation || ((rotate || local) && !rotation) || (scaling && !scale))
        return false;
    const ImPlane3D plane_2d = GetViewPlane(plot);
    ImPlot3DGizmoDrag& drag = plot.GizmoDrag;

    // Use the axis captured on press even when the cursor leaves the handle or plot.
    if (drag.ID == id && (!plot.Held || drag.Plane2D != plane_2d || !ImHasFlag(operations, drag.Operation)))
        drag = ImPlot3DGizmoDrag();
    if (drag.ID == id) {
        drag.LastFrame = ImGui::GetFrameCount();
        const bool valid_mouse = ImGui::IsMousePosValid(&mouse_pos);
        if (valid_mouse && drag.Operation == ImPlot3DGizmoFlags_Rotate) {
            ImPlot3DPoint direction;
            if (!RingDirection(mouse_pos, drag.StartPosition, drag.RotationAxis, direction))
                return false;

            // The captured axis is in world space, including when a local ring was picked.
            const double sine = drag.RotationAxis.Dot(drag.StartDirection.Cross(direction));
            const double cosine = drag.StartDirection.Dot(direction);
            const ImPlot3DQuat delta(atan2(sine, cosine), drag.RotationAxis);
            const ImPlot3DQuat next = (delta * drag.StartRotation).Normalized();
            const ImPlot3DQuat current(rotation[0], rotation[1], rotation[2], rotation[3]);
            // q and -q describe the same orientation. Keep components continuous across +/- pi.
            const double sign = next.Dot(current) < 0.0 ? -1.0 : 1.0;
            const float values[4] = {(float)(sign * next.x), (float)(sign * next.y), (float)(sign * next.z), (float)(sign * next.w)};
            bool _changed = false;
            for (int i = 0; i < 4; ++i) {
                if (rotation[i] != values[i]) {
                    rotation[i] = values[i];
                    _changed = true;
                }
            }
            changed = _changed;
        } else if (valid_mouse && drag.Operation == ImPlot3DGizmoFlags_Scale) {
            const ImVec2 delta = mouse_pos - drag.StartMouse;
            const double fraction = drag.Axis == -1 ? delta.x / 100.0 : ImDot(delta, drag.ScreenAxis) / ImLengthSqr(drag.ScreenAxis);
            const double factor = ImMax(0.01, 1.0 + fraction);
            bool _changed = false;
            for (int i = 0; i < 3; ++i) {
                if (i == drag.Plane2D || (drag.Axis != -1 && drag.Axis != i))
                    continue;
                const float value = (float)(drag.StartScale[i] * factor);
                if (scale[i] != value) {
                    scale[i] = value;
                    _changed = true;
                }
            }
            changed = _changed;
        } else if (valid_mouse) {
            const ImVec2 delta = mouse_pos - drag.StartMouse;
            const double fraction = ImDot(delta, drag.ScreenAxis) / ImLengthSqr(drag.ScreenAxis);
            const ImPlot3DPoint next = drag.StartPosition + drag.Offset * fraction;
            for (int i = 0; i < 3; i++) {
                if (i == plane_2d)
                    continue;
                const float value = (float)next[i];
                if (translation[i] != value) {
                    translation[i] = value;
                    changed = true;
                }
            }
        }
    }

    // Project the updated position so the handles follow the mouse in the same frame.
    const ImPlot3DPoint position(translation[0], translation[1], translation[2]);

    const ImPlot3DPoint world_axes[3] = {ImPlot3DPoint(1, 0, 0), ImPlot3DPoint(0, 1, 0), ImPlot3DPoint(0, 0, 1)};
    ImPlot3DQuat orientation;
    if (rotate || local || (scaling && rotation)) {
        const ImPlot3DQuat q(rotation[0], rotation[1], rotation[2], rotation[3]);
        if (q.Length() > 1e-8)
            orientation = q.Normalized();
    }
    // Extract only the twist about the view normal for local handles. Keep the full
    // object orientation for rotation drags and restore all three axes in 3D.
    ImPlot3DQuat handle_rotation = orientation;
    if (plane_2d != -1) {
        const ImPlot3DPoint normal = world_axes[plane_2d];
        const ImPlot3DPoint vector(orientation.x, orientation.y, orientation.z);
        const ImPlot3DPoint parallel = normal * vector.Dot(normal);
        const ImPlot3DQuat twist(parallel.x, parallel.y, parallel.z, orientation.w);
        handle_rotation = twist.Length() > 1e-8 ? twist.Normalized() : ImPlot3DQuat();
    }
    ImPlot3DPoint axes[3];
    for (int i = 0; i < 3; ++i)
        axes[i] = local ? handle_rotation * world_axes[i] : world_axes[i];

    // Keep the mesh visible through both the rings and the arrows.
    const int axis_alpha = 166; // 65% opacity
    const ImU32 colors[3] = {ImGui::GetColorU32(IM_COL32(255, 0, 0, axis_alpha)), ImGui::GetColorU32(IM_COL32(0, 255, 0, axis_alpha)),
                             ImGui::GetColorU32(IM_COL32(0, 0, 255, axis_alpha))};

    // Calculate the screen coordinates for the three axes

    const double axis_length = 1.0;

    const ImVec2 center = PlotToPixels(position);

    ImVec2 ends[3];
    bool visible[3] = {};

    for (int i = 0; i < 3; i++) {
        if (!translate || i == plane_2d)
            continue;
        ImPlot3DPoint endpoint = position + axes[i] * axis_length;
        ends[i] = PlotToPixels(endpoint);
        // An axis pointing at the camera can project to a single point.
        visible[i] = ImLengthSqr(ends[i] - center) >= 1.0f;
    }

    // The scale components act before rotation, so their handles follow the object's local axes.
    ImVec2 scale_ends[3];
    bool scale_visible[3] = {};
    if (scaling) {
        const double length = axis_length * (translate ? 1.35 : 1.0);
        for (int i = 0; i < 3; ++i) {
            if (i == plane_2d)
                continue;
            scale_ends[i] = PlotToPixels(position + (handle_rotation * world_axes[i]) * length);
            // Leave space between the end square and the uniform scale handle.
            scale_visible[i] = ImLengthSqr(scale_ends[i] - center) >= 12.0f * 12.0f;
        }
    }

    // Each ring lies in the plane spanned by the other two axes.
    GizmoRing rings[3];
    const ImPlot3DPoint* ring_axes = plane_2d == -1 ? axes : world_axes;
    if (rotate) {
        const double radius = axis_length * ((translate || scaling) ? 0.6 : 1.0);
        for (int i = 0; i < 3; ++i) {
            if (plane_2d != -1 && i != plane_2d)
                continue;
            const ImPlot3DPoint u = ring_axes[(i + 1) % 3] * radius;
            const ImPlot3DPoint v = ring_axes[(i + 2) % 3] * radius;
            // Ignore rings projected nearly edge-on: the cursor ray cannot reliably select an angle.
            const ImVec2 a = PlotToPixels(position + u) - center;
            const ImVec2 b = PlotToPixels(position + v) - center;
            const float area = ImAbs(a.x * b.y - a.y * b.x);
            if (!(area > 2.0f * ImSqrt(ImLengthSqr(a) + ImLengthSqr(b))))
                continue;
            rings[i].Visible = true;
            for (int j = 0; j < RingSegments; ++j) {
                const double angle = 2.0 * IM_PI * j / RingSegments;
                rings[i].Points[j] = PlotToPixels(position + u * cos(angle) + v * sin(angle));
            }
        }
    }

    // Pick the closest segment. A square takes priority over a line behind it.
    int hovered_axis = -1;
    ImPlot3DGizmoFlags hovered = ImPlot3DGizmoFlags_None;
    if (drag.ID == 0 && !ImHasFlag(plot.Flags, ImPlot3DFlags_NoInputs) && plot.Hovered && !plot.Items.Legend.Hovered) {
        const float hover_radius = 6.0f;
        float min_distance_sq = hover_radius * hover_radius;
        auto test_segment = [&](ImVec2 start, ImVec2 end, int axis, ImPlot3DGizmoFlags operation) {
            const ImVec2 closest = ImLineClosestPoint(start, end, mouse_pos);
            const float distance_sq = ImLengthSqr(mouse_pos - closest);
            if (distance_sq < min_distance_sq) {
                hovered_axis = axis;
                hovered = operation;
                min_distance_sq = distance_sq;
            }
        };
        for (int i = 0; i < 3; ++i) {
            if (visible[i])
                test_segment(center, ends[i], i, ImPlot3DGizmoFlags_Translate);
            if (scale_visible[i] && !translate)
                test_segment(center, scale_ends[i], i, ImPlot3DGizmoFlags_Scale);
            if (rings[i].Visible) {
                const ImVec2* points = rings[i].Points;
                for (int j = 0; j < RingSegments; ++j)
                    test_segment(points[j], points[(j + 1) % RingSegments], i, ImPlot3DGizmoFlags_Rotate);
            }
        }
        for (int i = 0; i < 3; ++i) {
            if (scale_visible[i] && ScaleBox(scale_ends[i]).Contains(mouse_pos)) {
                hovered = ImPlot3DGizmoFlags_Scale;
                hovered_axis = i;
            }
        }
        if (scaling && ScaleBox(center).Contains(mouse_pos)) {
            hovered = ImPlot3DGizmoFlags_Scale;
            hovered_axis = -1;
        }
    }

    if (hovered != ImPlot3DGizmoFlags_None && plot.Held && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        drag.ID = id;
        drag.Axis = hovered_axis;
        drag.Operation = hovered;
        drag.Plane2D = plane_2d;
        drag.LastFrame = ImGui::GetFrameCount();
        drag.StartMouse = mouse_pos;
        drag.StartPosition = position;
        if (hovered == ImPlot3DGizmoFlags_Rotate) {
            drag.RotationAxis = ring_axes[hovered_axis];
            drag.StartRotation = orientation;
            if (!RingDirection(mouse_pos, position, drag.RotationAxis, drag.StartDirection))
                drag = ImPlot3DGizmoDrag();
        } else if (hovered == ImPlot3DGizmoFlags_Scale) {
            drag.StartScale = ImPlot3DPoint(scale[0], scale[1], scale[2]);
            if (hovered_axis != -1)
                drag.ScreenAxis = scale_ends[hovered_axis] - center;
        } else {
            drag.ScreenAxis = ends[hovered_axis] - center;
            drag.Offset = axes[hovered_axis] * axis_length;
        }
    }

    // Keep all handles above the mesh, with the active handle drawn last.
    const int highlight = drag.ID == id ? drag.Axis : hovered_axis;
    const ImPlot3DGizmoFlags active = drag.ID == id ? drag.Operation : hovered;
    const ImU32 yellow = ImGui::GetColorU32(IM_COL32(255, 255, 0, 230));
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    if (plot.GizmoLayers._Count < 2)
        plot.GizmoLayers.Split(draw_list, 2);
    plot.GizmoLayers.SetCurrentChannel(draw_list, 1);
    for (int pass = 0; pass < 2; ++pass) {
        const bool selected = pass == 1;
        const float thickness = selected ? 3.0f : 2.0f;
        for (int i = 0; i < 3; ++i) {
            const ImU32 color = selected ? yellow : colors[i];
            const ImPlot3DGizmoFlags handle = i == highlight ? active : ImPlot3DGizmoFlags_None;
            if (visible[i] && (handle == ImPlot3DGizmoFlags_Translate) == selected) {
                const ImVec2 axis = ends[i] - center;
                const float length = ImSqrt(ImLengthSqr(axis));
                const ImVec2 dir = axis / length;
                const ImVec2 normal(-dir.y, dir.x);
                // Shorten the head on foreshortened axes and keep it inside the 6 px hover radius.
                const float head_length = ImMin(10.0f, length * 0.45f);
                const ImVec2 base = ends[i] - dir * head_length;
                const ImVec2 side = normal * (head_length * 0.5f);

                draw_list->AddLine(center, base, color, thickness);
                draw_list->AddTriangleFilled(ends[i], base + side, base - side, color);
            }
            if (rings[i].Visible && (handle == ImPlot3DGizmoFlags_Rotate) == selected) {
#if IMGUI_VERSION_NUM >= 19280
                draw_list->AddPolyline(rings[i].Points, RingSegments, color, thickness, ImDrawFlags_Closed);
#else
                draw_list->AddPolyline(rings[i].Points, RingSegments, color, ImDrawFlags_Closed, thickness);
#endif
            }
            if (scale_visible[i] && (handle == ImPlot3DGizmoFlags_Scale) == selected) {
                if (!translate)
                    draw_list->AddLine(center, scale_ends[i], color, thickness);
                DrawScaleBox(draw_list, scale_ends[i], color);
            }
        }
    }
    if (scaling) {
        const bool uniform = highlight == -1 && active == ImPlot3DGizmoFlags_Scale;
        DrawScaleBox(draw_list, center, uniform ? yellow : ImGui::GetColorU32(IM_COL32(255, 255, 255, 210)));
    }
    plot.GizmoLayers.SetCurrentChannel(draw_list, 0);

    return changed;
}
} // namespace ImPlot3D
