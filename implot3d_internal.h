// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 Breno Cunha Queiroz

// ImPlot3D v0.6 WIP

// Acknowledgments:
//  ImPlot3D is heavily inspired by ImPlot
//  (https://github.com/epezent/implot) by Evan Pezent,
//  and follows a similar code style and structure to
//  maintain consistency with ImPlot's API.

// Table of Contents:
// [SECTION] Generic Helpers
// [SECTION] Internal Enumerations
// [SECTION] Callbacks
// [SECTION] Structs
// [SECTION] Context Pointer
// [SECTION] Context Utils
// [SECTION] Style Utils
// [SECTION] Item Utils
// [SECTION] Plot Utils
// [SECTION] Setup Utils
// [SECTION] Locator

#pragma once

#ifndef IMPLOT3D_VERSION
#include "implot3d.h"
#endif

#ifndef IMGUI_DISABLE
#include "imgui_internal.h"
#include "implot_internal.h" // ImPlot context: colormaps and style colors are shared with ImPlot

//-----------------------------------------------------------------------------
// [SECTION] Generic Helpers
//-----------------------------------------------------------------------------

namespace ImPlot3D {

// The generic helpers (ImLog10, ImSinh, ImAsinh, ImHasFlag, ImFlipFlag, ImPosMod, ImDoubleBits, ImNan, ImNanOrInf, ImConstrainNan,
// ImAlmostEqual, FillRange, ...) come from implot_internal.h. The two below behave differently from ImPlot's ImRemap01 and ImConstrainInf.

// Linearly remaps x from [x0 x1] to [0 1]. Unlike ImPlot's ImRemap01, returns 0 for a zero-sized range instead of dividing by zero
template <typename T> static inline T ImRemap01Safe(T x, T x0, T x1) { return (x1 - x0) ? ((x - x0) / (x1 - x0)) : 0; }
// Turns infinity to floating point maximums
// Unlike ImPlot's ImConstrainInf, clamped to half DBL_MAX to prevent overflow in size calculations (Max - Min)
static inline double ImConstrainInf3D(double val) {
    const double max_val = DBL_MAX * 0.5;
    return val >= max_val ? max_val : val <= -max_val ? -max_val : val;
}

} // namespace ImPlot3D

//------------------------------------------------------------------------------
// [SECTION] Callbacks
//------------------------------------------------------------------------------

// Same as ImPlotLocator, without the vertical flag (3D axes have no orientation) and with an ImPlot3DRange
typedef void (*ImPlot3DLocator)(ImPlotTicker& ticker, const ImPlot3DRange& range, float pixels, ImPlotFormatter formatter, void* formatter_data);

//-----------------------------------------------------------------------------
// [SECTION] Structs
//-----------------------------------------------------------------------------

struct ImDrawList3D {
    // [Internal] Define which texture should be used when rendering triangles.
    struct ImTextureBufferItem {
        ImTextureRef TexRef;
        unsigned int VtxIdx;
    };

    ImVector<ImU32> IdxBuffer;       // Index buffer (always 32-bit; narrowed to ImDrawIdx, in chunks, when moved to the ImGui draw list)
    ImVector<ImDrawVert> VtxBuffer; // Vertex buffer
    ImVector<double> ZBuffer;       // Z buffer. Depth value for each triangle
    unsigned int _VtxCurrentIdx;    // [Internal] current vertex index
    ImDrawVert* _VtxWritePtr; // [Internal] point within VtxBuffer.Data after each add command (to avoid using the ImVector<> operators too much)
    ImU32* _IdxWritePtr;       // [Internal] point within IdxBuffer.Data after each add command (to avoid using the ImVector<> operators too much)
    double* _ZWritePtr;       // [Internal] point within ZBuffer.Data after each add command (to avoid using the ImVector<> operators too much)
    ImVector<ImTextureBufferItem> _TextureBuffer; // [Internal] buffer for SetTexture/ResetTexture
    ImDrawListSharedData* _SharedData;            // [Internal] shared draw list data
    ImDrawList* _ParentDrawList; // [Internal] viewport's real ImDrawList, used to reach ImGui-internal helpers (e.g. _SelectLineTexture())

    ImDrawList3D() {
        _SharedData = nullptr;
        _ParentDrawList = nullptr;
        ResetBuffers();
    }

    void PrimReserve(int idx_count, int vtx_count);
    void PrimUnreserve(int idx_count, int vtx_count);

    void SetTexture(ImTextureRef tex_ref);
    void ResetTexture();

    void SortedMoveToImGuiDrawList();

    void ResetBuffers() {
        IdxBuffer.clear();
        VtxBuffer.clear();
        ZBuffer.clear();
        _VtxCurrentIdx = 0;
        _VtxWritePtr = VtxBuffer.Data;
        _IdxWritePtr = IdxBuffer.Data;
        _ZWritePtr = ZBuffer.Data;
        _TextureBuffer.clear();
        ResetTexture();
    }

    constexpr static unsigned int MaxIdx() { return 4294967295u; }
};

// Holds axis information
struct ImPlot3DAxis {
    // Flags
    ImPlot3DAxisFlags Flags;
    ImPlot3DAxisFlags PreviousFlags;
    // Range
    ImPlot3DRange Range;
    ImPlotCond RangeCond;
    double NDCScale;
    ImPlotScale Scale;
    // Label
    ImGuiTextBuffer Label;
    // Ticks
    ImPlotTicker Ticker;
    ImPlotFormatter Formatter;
    void* FormatterData;
    ImPlot3DLocator Locator;
    bool ShowDefaultTicks;
    // Scale
    ImPlotTransform TransformForward; // Custom axis forward transform
    ImPlotTransform TransformInverse; // Custom axis inverse transform
    void* TransformData;                // Custom transform data set by the user
    ImPlot3DRange ScaledRange;          // Cached scaled range values
    // Fit data
    bool FitThisFrame;
    ImPlot3DRange FitExtents;
    // Constraints
    ImPlot3DRange ConstraintRange;
    ImPlot3DRange ConstraintZoom;
    // User input
    bool Hovered;
    bool Held;
    // Cached colors
    ImU32 ColorBg;
    ImU32 ColorHov;
    ImU32 ColorAct;

    // Constructor
    ImPlot3DAxis() {
        PreviousFlags = Flags = ImPlot3DAxisFlags_None;
        // Range
        Range.Min = 0.0;
        Range.Max = 1.0;
        RangeCond = ImPlotCond_None;
        // Scale
        NDCScale = 1.0;
        Scale = ImPlotScale_Linear;
        TransformForward = TransformInverse = nullptr;
        TransformData = nullptr;
        // Ticks
        Formatter = nullptr;
        FormatterData = nullptr;
        Locator = nullptr;
        ShowDefaultTicks = true;
        // Fit data
        FitThisFrame = true;
        FitExtents = ImPlot3DRange(HUGE_VAL, -HUGE_VAL);
        // Constraints
        ConstraintRange = ImPlot3DRange(-INFINITY, INFINITY);
        ConstraintZoom = ImPlot3DRange(DBL_MIN, INFINITY);
        // User input
        Hovered = false;
        Held = false;
        // Cached colors
        ColorBg = ColorHov = ColorAct = IM_COL32_BLACK_TRANS;
    }

    inline void Reset() {
        RangeCond = ImPlotCond_None;
        // Scale
        Scale = ImPlotScale_Linear;
        TransformForward = TransformInverse = nullptr;
        TransformData = nullptr;
        // Ticks
        Ticker.Reset();
        Formatter = nullptr;
        FormatterData = nullptr;
        Locator = nullptr;
        ShowDefaultTicks = true;
        // Fit data
        FitExtents = ImPlot3DRange(HUGE_VAL, -HUGE_VAL);
        // Constraints
        ConstraintRange = ImPlot3DRange(-INFINITY, INFINITY);
        ConstraintZoom = ImPlot3DRange(DBL_MIN, INFINITY);
    }

    inline void SetRange(double v1, double v2) {
        v1 = ImConstrainNan(ImPlot3D::ImConstrainInf3D(v1));
        v2 = ImConstrainNan(ImPlot3D::ImConstrainInf3D(v2));
        Range.Min = ImMin(v1, v2);
        Range.Max = ImMax(v1, v2);
        Constrain();
        UpdateTransformCache();
    }

    inline bool SetMin(double _min, bool force = false) {
        if (!force && IsLockedMin())
            return false;
        _min = ImConstrainNan(ImPlot3D::ImConstrainInf3D(_min));

        // Constraints
        if (_min < ConstraintRange.Min)
            _min = ConstraintRange.Min;
        double zoom = Range.Max - _min;
        if (zoom < ConstraintZoom.Min)
            _min = Range.Max - ConstraintZoom.Min;
        if (zoom > ConstraintZoom.Max)
            _min = Range.Max - ConstraintZoom.Max;

        // Ensure min is less than max
        if (_min >= Range.Max)
            return false;

        Range.Min = _min;
        UpdateTransformCache();
        return true;
    }

    inline bool SetMax(double _max, bool force = false) {
        if (!force && IsLockedMax())
            return false;
        _max = ImConstrainNan(ImPlot3D::ImConstrainInf3D(_max));

        // Constraints
        if (_max > ConstraintRange.Max)
            _max = ConstraintRange.Max;
        double zoom = _max - Range.Min;
        if (zoom < ConstraintZoom.Min)
            _max = Range.Min + ConstraintZoom.Min;
        if (zoom > ConstraintZoom.Max)
            _max = Range.Min + ConstraintZoom.Max;

        // Ensure max is greater than min
        if (_max <= Range.Min)
            return false;

        Range.Max = _max;
        UpdateTransformCache();
        return true;
    }

    inline void Constrain() {
        Range.Min = ImConstrainNan(ImPlot3D::ImConstrainInf3D(Range.Min));
        Range.Max = ImConstrainNan(ImPlot3D::ImConstrainInf3D(Range.Max));
        if (Range.Min < ConstraintRange.Min)
            Range.Min = ConstraintRange.Min;
        if (Range.Max > ConstraintRange.Max)
            Range.Max = ConstraintRange.Max;
        double zoom = Range.Size();
        if (zoom < ConstraintZoom.Min) {
            double delta = (ConstraintZoom.Min - zoom) * 0.5;
            Range.Min -= delta;
            Range.Max += delta;
        }
        if (zoom > ConstraintZoom.Max) {
            double delta = (zoom - ConstraintZoom.Max) * 0.5;
            Range.Min += delta;
            Range.Max -= delta;
        }
        if (Range.Max <= Range.Min)
            Range.Max = Range.Min + DBL_EPSILON;
    }

    inline void UpdateTransformCache() {
        if (TransformForward != nullptr) {
            ScaledRange.Min = TransformForward(Range.Min, TransformData);
            ScaledRange.Max = TransformForward(Range.Max, TransformData);
        } else {
            ScaledRange.Min = Range.Min;
            ScaledRange.Max = Range.Max;
        }
    }

    inline double PlotToNDC(double plt) const {
        if (TransformForward != nullptr) {
            double s = TransformForward(plt, TransformData);
            return (s - ScaledRange.Min) / (ScaledRange.Max - ScaledRange.Min);
        }
        return (plt - Range.Min) / (Range.Max - Range.Min);
    }

    inline double NDCToPlot(double t) const {
        if (TransformInverse != nullptr) {
            double s = t * (ScaledRange.Max - ScaledRange.Min) + ScaledRange.Min;
            return TransformInverse(s, TransformData);
        }
        return Range.Min + t * (Range.Max - Range.Min);
    }

    inline bool IsRangeLocked() const { return RangeCond == ImPlotCond_Always; }
    inline bool IsLockedMin() const { return IsRangeLocked() || ImHasFlag(Flags, ImPlot3DAxisFlags_LockMin); }
    inline bool IsLockedMax() const { return IsRangeLocked() || ImHasFlag(Flags, ImPlot3DAxisFlags_LockMax); }
    inline bool IsLocked() const { return IsLockedMin() && IsLockedMax(); }
    inline bool IsInputLockedMin() const { return IsLockedMin() || IsAutoFitting(); }
    inline bool IsInputLockedMax() const { return IsLockedMax() || IsAutoFitting(); }
    inline bool IsInputLocked() const { return IsLocked() || IsAutoFitting(); }

    inline bool IsPanLocked(bool increasing) {
        if (ImHasFlag(Flags, ImPlot3DAxisFlags_PanStretch)) {
            return IsInputLocked();
        } else {
            if (IsLockedMin() || IsLockedMax() || IsAutoFitting())
                return false;
            if (increasing)
                return Range.Max == ConstraintRange.Max;
            else
                return Range.Min == ConstraintRange.Min;
        }
    }

    inline void SetLabel(const char* label) {
        Label.Buf.shrink(0);
        if (label && ImGui::FindRenderedTextEnd(label, nullptr) != label)
            Label.append(label, label + strlen(label) + 1);
    }

    inline const char* GetLabel() const { return Label.Buf.Data; }

    inline double NDCSize() const {
        // By default, the axis span from NDC -0.5 to 0.5, so size is 1.0
        // If NDCScale is applied, the size is scaled accordingly
        return NDCScale;
    }

    inline void SetAspect(double units_per_ndc_unit) {
        double new_size = units_per_ndc_unit * NDCSize();
        double delta = (new_size - Range.Size()) * 0.5;
        if (IsLocked())
            return;
        else if (IsLockedMin() && !IsLockedMax())
            SetRange(Range.Min, Range.Max + 2 * delta);
        else if (!IsLockedMin() && IsLockedMax())
            SetRange(Range.Min - 2 * delta, Range.Max);
        else
            SetRange(Range.Min - delta, Range.Max + delta);
    }

    double GetAspect() const { return Range.Size() / NDCSize(); }

    bool HasLabel() const;
    bool HasGridLines() const;
    bool HasTickLabels() const;
    bool HasTickMarks() const;
    bool IsAutoFitting() const;
    void ExtendFit(double value);
    void ApplyFit();
};

// Holds plot state information that must persist after EndPlot
struct ImPlot3DPlot {
    ImGuiID ID;
    ImPlot3DFlags Flags;
    ImPlot3DFlags PreviousFlags;
    ImGuiTextBuffer Title;
    bool JustCreated;
    bool Initialized;
    // Bounding rectangles
    ImRect FrameRect;  // Outermost bounding rectangle that encapsulates whole the plot/title/padding/etc
    ImRect CanvasRect; // Frame rectangle reduced by padding
    ImRect PlotRect;   // Bounding rectangle for the actual plot area
    // Rotation & axes & box
    ImPlot3DQuat InitialRotation; // Initial rotation quaternion
    ImPlot3DQuat Rotation;        // Current rotation quaternion
    ImPlotCond RotationCond;
    ImPlot3DAxis Axes[3]; // X, Y, Z axes
    // Animation
    float AnimationTime;               // Remaining animation time
    ImPlot3DQuat RotationAnimationEnd; // End rotation for animation
    // User input
    bool SetupLocked;
    bool Hovered;
    bool Held;
    int HeldEdgeIdx;                // Index of the edge being held
    int HeldPlaneIdx;               // Index of the plane being held
    ImPlot3DPoint DragRotationAxis; // Axis of rotation for the duration of a drag
    // Fit data
    bool FitThisFrame;
    // Items
    ImPlotItemGroup Items;
    // 3D draw list
    ImDrawList3D DrawList;
    // Misc
    bool ContextClick; // True if context button was clicked (to distinguish from double click)
    bool OpenContextThisFrame;

    ImPlot3DPlot() {
        PreviousFlags = Flags = ImPlot3DFlags_None;
        JustCreated = true;
        Initialized = false;
        InitialRotation = ImPlot3DQuat(-0.513269, -0.212596, -0.318184, 0.76819);
        Rotation = ImPlot3DQuat(0.0, 0.0, 0.0, 1.0);
        RotationCond = ImPlotCond_None;
        for (int i = 0; i < 3; i++)
            Axes[i] = ImPlot3DAxis();
        AnimationTime = 0.0f;
        RotationAnimationEnd = Rotation;
        SetupLocked = false;
        Hovered = Held = false;
        HeldEdgeIdx = -1;
        HeldPlaneIdx = -1;
        DragRotationAxis = ImPlot3DPoint(0.0, 0.0, 0.0);
        FitThisFrame = true;
        ContextClick = false;
        OpenContextThisFrame = false;
    }

    inline void SetTitle(const char* title) {
        Title.Buf.shrink(0);
        if (title && ImGui::FindRenderedTextEnd(title, nullptr) != title)
            Title.append(title, title + strlen(title) + 1);
    }
    inline bool HasTitle() const { return !Title.empty() && !ImHasFlag(Flags, ImPlot3DFlags_NoTitle); }
    inline const char* GetTitle() const { return Title.Buf.Data; }
    inline bool IsRotationLocked() const { return RotationCond == ImPlotCond_Always; }

    // Extends the fit range of all three axes to include the provided point
    void ExtendFit(const ImPlot3DPoint& point);

    // Returns the minimum of the range in all three dimensions
    ImPlot3DPoint RangeMin() const;

    // Returns the maximum of the range in all three dimensions
    ImPlot3DPoint RangeMax() const;

    // Returns the point at the center of the range in all three dimensions
    ImPlot3DPoint RangeCenter() const;

    // Sets the range of all three axes
    void SetRange(const ImPlot3DPoint& min, const ImPlot3DPoint& max);

    // Returns the scale of the plot view (constant to convert from NDC coordinates to pixels coordinates)
    float GetViewScale() const;

    // Returns the scale of the plot box in each dimension
    ImPlot3DPoint GetBoxScale() const;

    // Applies equal aspect ratio constraint using the specified axis as reference.
    // Other axes are adjusted to match the reference axis's aspect ratio (units per NDC unit).
    void ApplyEqualAspect(ImAxis3D ref_axis);
};

struct ImPlot3DContext {
    ImPool<ImPlot3DPlot> Plots;
    ImPlot3DPlot* CurrentPlot;
    ImPlotItemGroup* PreviousItems; // ImPlot's CurrentItems before BeginPlot, restored by EndPlot
    bool NextItemAutoLine;          // The current item's spec left LineColor automatic (mesh lines are drawn only for explicit colors)
    bool NextItemAutoFill;          // The current item's spec left FillColor automatic (surfaces then fill from the colormap)
    ImPlot3DStyle Style;
    ImPlot3DInputMap InputMap;
    ImVector<ImGuiStyleMod> StyleModifiers;
};

//-----------------------------------------------------------------------------
// [SECTION] Context Pointer
//-----------------------------------------------------------------------------

namespace ImPlot3D {

#ifndef GImPlot3D
extern IMPLOT3D_API ImPlot3DContext* GImPlot3D; // Current context pointer
#endif

//-----------------------------------------------------------------------------
// [SECTION] Context Utils
//-----------------------------------------------------------------------------

IMPLOT3D_API void InitializeContext(ImPlot3DContext* ctx); // Initialize ImPlot3DContext
IMPLOT3D_API void ResetContext(ImPlot3DContext* ctx);      // Reset ImPlot3DContext

//-----------------------------------------------------------------------------
// [SECTION] Style Utils
//-----------------------------------------------------------------------------

IMPLOT3D_API bool IsColorAuto(const ImVec4& col);

// Returns white or black text given background color
static inline ImU32 CalcTextColor(const ImVec4& bg) {
    return (bg.x * 0.299f + bg.y * 0.587f + bg.z * 0.114f) > 0.5f ? IM_COL32_BLACK : IM_COL32_WHITE;
}
static inline ImU32 CalcTextColor(ImU32 bg) { return CalcTextColor(ImGui::ColorConvertU32ToFloat4(bg)); }

//-----------------------------------------------------------------------------
// [SECTION] Item Utils
//-----------------------------------------------------------------------------

// Begins a new item in the current 3D plot: registers it in the plot's ImPlotItemGroup and stages its spec into ImPlot's
// NextItemData (read it with ImPlot::GetItemData()). Returns false if the item should not be plotted
IMPLOT3D_API bool BeginItem(const char* label_id, const ImPlotSpec& spec = ImPlotSpec(), const ImVec4& item_col = IMPLOT_AUTO_COL,
                            ImPlotMarker item_mkr = ImPlotMarker_Invalid);
IMPLOT3D_API void EndItem();

// Busts the item cache of every 3D plot and, through ImPlot::BustItemCache, of every 2D plot
IMPLOT3D_API void BustItemCache();

// TODO move to another place
IMPLOT3D_API void AddTextRotated(ImDrawList* draw_list, ImVec2 pos, float angle, ImU32 col, const char* text_begin, const char* text_end = nullptr);

//-----------------------------------------------------------------------------
// [SECTION] Plot Utils
//-----------------------------------------------------------------------------

// Gets the current plot from ImPlot3DContext
IMPLOT3D_API ImPlot3DPlot* GetCurrentPlot();

// Busts the cache for every plot in the current context
IMPLOT3D_API void BustPlotCache();

IMPLOT3D_API ImVec2 GetFramePos();  // Get the current frame position (top-left) in pixels
IMPLOT3D_API ImVec2 GetFrameSize(); // Get the current frame size in pixels

// Convert a position in the current plot's coordinate system to the current plot's normalized device coordinate system (NDC)
// When the cube's aspect ratio is [1,1,1], the NDC ranges from [-0.5, 0.5] along each axis
IMPLOT3D_API ImPlot3DPoint PlotToNDC(const ImPlot3DPoint& point);
IMPLOT3D_API ImPlot3DPoint NDCToPlot(const ImPlot3DPoint& point);
// Convert a position in the current plot's NDC to pixels
IMPLOT3D_API ImVec2 NDCToPixels(const ImPlot3DPoint& point);
// Convert a pixel coordinate to a ray in the NDC
IMPLOT3D_API ImPlot3DRay PixelsToNDCRay(const ImVec2& pix);
// Convert a ray in the NDC to a ray in the current plot's coordinate system
IMPLOT3D_API ImPlot3DRay NDCRayToPlotRay(const ImPlot3DRay& ray);

//-----------------------------------------------------------------------------
// [SECTION] Setup Utils
//-----------------------------------------------------------------------------

IMPLOT3D_API void SetupLock();

//------------------------------------------------------------------------------
// [SECTION] Locator
//------------------------------------------------------------------------------

// Transforms and formatters are ImPlot's (ImPlot::TransformForward_Log10, ImPlot::Formatter_Default, ...). The locators below are thin
// wrappers over ImPlot's tick helpers (ImPlot::AddTicksLinear, ImPlot::Locator_Log10, ImPlot::Locator_SymLog) with ImPlot3D's tick density.
void Locator_Default(ImPlotTicker& ticker, const ImPlot3DRange& range, float pixels, ImPlotFormatter formatter, void* formatter_data);
void Locator_Log10(ImPlotTicker& ticker, const ImPlot3DRange& range, float pixels, ImPlotFormatter formatter, void* formatter_data);
void Locator_SymLog(ImPlotTicker& ticker, const ImPlot3DRange& range, float pixels, ImPlotFormatter formatter, void* formatter_data);

} // namespace ImPlot3D

#endif // #ifndef IMGUI_DISABLE
