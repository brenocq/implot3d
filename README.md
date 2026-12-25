> [!IMPORTANT]
> **ImPlot3D now requires [ImPlot](https://github.com/epezent/implot) to build.** Always update ImPlot3D and ImPlot together to their latest compatible versions to avoid build errors.
>
> Until ImPlot v1.2 is released, use the ImPlot revision pinned in [the example's CMake file](example/CMakeLists.txt).

# ImPlot3D

<div align="center">
  <img src="https://github.com/user-attachments/assets/6d4dacc8-ddf5-445b-a595-80f83befd626" width="270"/>
  <img src="https://github.com/user-attachments/assets/69c6d660-54c9-42aa-bac4-22bb19749e4b" width="270"/>
  <img src="https://github.com/user-attachments/assets/93f5dfda-cf6f-4e24-ae07-11e03be27f7a" width="270"/>
</div>

<div align="center">
  <img src="https://github.com/user-attachments/assets/b7279508-d63e-4546-8cba-c69c7bf16c47" width="270"/>
  <img src="https://github.com/user-attachments/assets/434187eb-3449-472b-b443-03140b7c9a9f" width="270"/>
  <img src="https://github.com/user-attachments/assets/94cab1c6-0980-45c5-a6a1-8781f536a2ef" width="270"/>
</div>

<h6 align="center">
    <a href="https://pthom.github.io/imgui_explorer/?lib=implot3d">Online Manual</a>
    ·
    <a href="https://github.com/brenocq/implot3d/discussions">Discussions</a>
    ·
    <a href="https://github.com/brenocq/implot3d#-contributing">Contributing</a>
</h6>

<div align="center">
  <img src="https://github.com/brenocq/implot3d/actions/workflows/linux.yml/badge.svg" alt="🐧 Linux"/>
  <img src="https://github.com/brenocq/implot3d/actions/workflows/macos.yml/badge.svg" alt="🍎 MacOS"/>
  <img src="https://github.com/brenocq/implot3d/actions/workflows/windows.yml/badge.svg" alt="🪟 Windows"/>
</div>

ImPlot3D is an extension of [ImPlot](https://github.com/epezent/implot) that provides easy-to-use, high-performance 3D plotting for [Dear ImGui](https://github.com/ocornut/imgui). It reuses ImPlot's style, colormaps, items, legend and input map, so a project that already uses ImPlot can add 3D plots with the same look and a familiar API. ImPlot3D is designed for rendering 3D plots with customizable markers, lines, surfaces, and meshes, providing an ideal solution for applications requiring visual representation of 3D data.

## 🚀 Features
- GPU-accelerated rendering
- Multiple plot types:
  - Line plots
  - Scatter plots
  - Surface plots
  - Quad plots
  - Triangle plots
  - Mesh plots
  - Text plots
  - Image plots
- Rotate, pan, and zoom 3D plots interactively
- Several plot styling options: 10 marker types, adjustable marker sizes, line weights, outline colors, fill colors, etc.
- 16 built-in colormaps and support for user-added colormaps (shared with ImPlot)
- Optional plot titles, axis labels, and grid labels
- Optional and configurable legends with toggle buttons to quickly show/hide plot items
- Default styling based on the current ImGui theme, or completely custom plot styles

## 🚧 Feature Roadmap
- ✨ The cards below are automatically updated to reflect the [Issues](https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20sort%3Aupdated-desc)
- 💡 Click on a card to explore the task progress
- 🤝 Your reactions guide development! Add a ❤️ to your favorite features

<div align="center">
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20label%3Astatus%3Aidea"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/status_idea.svg"/></a>
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20label%3Astatus%3Atodo"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/status_todo.svg"/></a>
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20label%3Astatus%3Adoing"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/status_doing.svg"/></a>
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20label%3Astatus%3Areview"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/status_review.svg"/></a>
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20label%3Astatus%3Adone"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/status_done.svg"/></a>
</div>

<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_0.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_0.svg"/></a>
</div>
<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_1.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_1.svg"/></a>
</div>
<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_2.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_2.svg"/></a>
</div>
<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_3.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_3.svg"/></a>
</div>
<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_4.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_4.svg"/></a>
</div>
<div align="center">
  <a href="https://redirect.brenocq.com/?url=https://raw.githubusercontent.com/brenocq/implot3d/refs/heads/generated-svgs/issue_5.svg"><img src="https://github.com/brenocq/implot3d/blob/generated-svgs/issue_5.svg"/></a>
</div>
<div align="center">
  <a href="https://github.com/brenocq/implot3d/issues?q=is%3Aissue%20sort%3Aupdated-desc"><img src="https://github.com/user-attachments/assets/e3deab96-be62-42b4-886b-a8509ffe761a"/></a>
</div>


## 🛠️ Usage
The ImPlot3D API is designed to feel very similar to Dear ImGui and ImPlot. Create the ImGui, ImPlot and ImPlot3D contexts in that order (see Integration below). You start by calling `ImPlot3D::BeginPlot()` to initialize a 3D plot, followed by plotting various data using the `PlotX` functions (e.g., `PlotLine()` , `PlotScatter()` , `PlotSurface()` ). Finally, you end the plot with ` ImPlot3D::EndPlot()` .

```cpp
float x_data[1000] = ...;
float y_data[1000] = ...;
float z_data[1000] = ...;

ImGui::Begin("My Window");
if (ImPlot3D::BeginPlot("My Plot")) {
    ImPlot3D::PlotLine("My Line Plot", x_data, y_data, z_data, 1000);
    ImPlot3D::PlotScatter("My Scatter Plot", x_data, y_data, z_data, 1000);
    ...
    ImPlot3D::EndPlot();
}
ImGui::End();
```

## 🎨 Demos
A comprehensive example showcasing ImPlot3D features can be found in `implot3d_demo.cpp`. Add this file to your project and call `ImPlot3D::ShowDemoWindow()` in your update loop. This demo provides a wide variety of 3D plotting examples, serving as a reference for creating different types of 3D plots. The demo is regularly updated to reflect new features and plot types, so be sure to revisit it with each release!

This demo is also [available online](https://traineq.org/implot_demo/src/implot_demo.html), thanks to [this project](https://github.com/pthom/implot_demo): this way, you can test ImPlot3D and ImPlot right away.

## ⚙️ Integration
To integrate ImPlot3D into your application, follow these steps:

1. Ensure you have a working Dear ImGui environment and add [ImPlot](https://github.com/epezent/implot) to your project. Until ImPlot v1.2 is released, use the [ImPlot revision pinned by the example](https://github.com/epezent/implot/tree/4dbf8a5855cc7bee43b2643715fbfe1fdfb03434). ImPlot3D uses `implot_internal.h` and `implot_items_internal.h` from that revision.
2. Add the following source files to your project (next to ImPlot's `implot.cpp` and `implot_items.cpp`): `implot3d.h`, `implot3d.cpp`, `implot3d_internal.h`, `implot3d_items.cpp`. Optionally, include `implot3d_demo.cpp` for examples and `implot3d_meshes.cpp` to support pre-loaded meshes. Alternatively, you can get ImPlot3D using [vcpkg](https://vcpkg.link/ports/implot3d).
3. Create and destroy the contexts in this order: ImGui, ImPlot, then ImPlot3D (destroy them in reverse). ImPlot3D requires the ImPlot context to exist, so ImPlot's is created first and destroyed last:
  ```cpp
  ImGui::CreateContext();
  ImPlot::CreateContext();
  ImPlot3D::CreateContext();
  ...
  ImPlot3D::DestroyContext();
  ImPlot::DestroyContext();
  ImGui::DestroyContext();
  ```

You're now ready to start plotting in 3D!

## 🔄 Migrating to v0.6
v0.6 is a breaking release: ImPlot3D now builds on ImPlot, so everything the two libraries had in common was removed from ImPlot3D and you use ImPlot's. There are no compatibility shims; the old names stop compiling, and the lists below are the fix. Search and replace covers most of it. The full details are in the API BREAKING CHANGES log at the top of `implot3d.cpp`.

#### Setup
- Add ImPlot's `implot.cpp` and `implot_items.cpp` to your project. Use the same ImPlot revision as `example/CMakeLists.txt`.
- Create `ImPlot::CreateContext()` before `ImPlot3D::CreateContext()`, and destroy it after.

```cpp
// Before
ImGui::CreateContext();
ImPlot3D::CreateContext();
...
ImPlot3D::DestroyContext();
ImGui::DestroyContext();

// After
ImGui::CreateContext();
ImPlot::CreateContext();
ImPlot3D::CreateContext();
...
ImPlot3D::DestroyContext();
ImPlot::DestroyContext();
ImGui::DestroyContext();
```

#### Testing paired changes

The example uses the published ImPlot revision pinned in `example/CMakeLists.txt`. That revision assumes an active 2D plot in `ImPlot::IsLegendEntryHovered` and `ImPlot::BeginLegendPopup`. Avoid those two calls in 3D plots with this pin. To test the corresponding ImPlot fix locally, use a separate build directory and an absolute path to the paired checkout.

```sh
cmake -S example -B build-paired -DFETCHCONTENT_SOURCE_DIR_IMPLOT=/absolute/path/to/implot \
    -DIMPLOT3D_BUILD_VERIFY_TOOLS=ON -DIMPLOT3D_VERIFY_PAIRED_LEGEND=ON
cmake --build build-paired --target verify_plots
./build-paired/verify_plots
```

The optional test moves the mouse over a 3D legend entry and right-clicks to open its popup. Publish the ImPlot fix first, then update the example pin. Before releasing ImPlot3D, remove the temporary CMake option and the `IMPLOT3D_VERIFY_PAIRED_LEGEND` guards in `.github/verify_plots.cpp` so the interaction runs in every Linux CI build.

#### Colors and colormaps
- `ImPlot3DCol_XXX` -> `ImPlotCol_XXX`, `ImPlot3DColormap_XXX` -> `ImPlotColormap_XXX`
- `ImPlot3D::PushStyleColor` / `PopStyleColor` -> `ImPlot::XXX`
- To resolve automatic colors, use `ImPlot3D::GetStyleColorVec4(ImPlotCol_PlotBg)` or `ImPlot3D::GetStyleColorU32(ImPlotCol_PlotBg)` from `implot3d.h`.
- `ImPlot3D::StyleColorsAuto/Dark/Light/Classic` and `ShowStyleSelector` -> `ImPlot::XXX`
- `ImPlot3D::AddColormap` / `PushColormap` / `PopColormap` / `GetColormap*` / `SampleColormap` / `ShowColormapSelector` -> `ImPlot::XXX`
- `ImPlot3DStyle::Colors` / `GetColor` / `SetColor` -> `ImPlot::GetStyle().Colors`; `ImPlot3DStyle::Colormap` -> `ImPlot::GetStyle().Colormap`

```cpp
// Before
ImPlot3D::PushColormap(ImPlot3DColormap_Viridis);
ImPlot3D::PushStyleColor(ImPlot3DCol_PlotBg, ImVec4(0, 0, 0, 1));
// After
ImPlot::PushColormap(ImPlotColormap_Viridis);
ImPlot::PushStyleColor(ImPlotCol_PlotBg, ImVec4(0, 0, 0, 1));
```

ImPlot's selector refreshes 2D items. To refresh cached 3D colors too, call the public `ImPlot3D::BustItemCache()` outside plots when the selection changes. This resets item visibility and automatic colors in all 2D and 3D plots.

```cpp
if (ImPlot::ShowColormapSelector("Palette"))
    ImPlot3D::BustItemCache();
```

#### Items and spec
- `ImPlot3DSpec` -> `ImPlotSpec`, `ImPlot3DProp_XXX` -> `ImPlotProp_XXX`
- `ImPlot3DMarker_XXX` -> `ImPlotMarker_XXX`, `ImPlot3DItemFlags_XXX` -> `ImPlotItemFlags_XXX`
- `ImPlot3DLocation_XXX` -> `ImPlotLocation_XXX`, `ImPlot3DCond_XXX` -> `ImPlotCond_XXX`
- `IMPLOT3D_AUTO` / `IMPLOT3D_AUTO_COL` -> `IMPLOT_AUTO` / `IMPLOT_AUTO_COL`, `ImPlot3D::NextMarker` -> `ImPlot::NextMarker`
- Removed: `ImPlot3DStyle::LineWeight` / `Marker` / `MarkerSize` / `FillAlpha` (and the matching `ImPlot3DStyleVar_XXX`). Set them per item through `ImPlotSpec`.

```cpp
// Before
ImPlot3D::PlotLine("Line", xs, ys, zs, count, {ImPlot3DProp_LineWeight, 2.0f, ImPlot3DProp_Marker, ImPlot3DMarker_Square});
// After
ImPlot3D::PlotLine("Line", xs, ys, zs, count, {ImPlotProp_LineWeight, 2.0f, ImPlotProp_Marker, ImPlotMarker_Square});
```

#### Legend
- `ImPlot3DLegendFlags_XXX` -> `ImPlotLegendFlags_XXX`; `ImPlot3D::SetupLegend` takes `ImPlotLocation` and `ImPlotLegendFlags`
- `ImPlotLegendFlags_Horizontal` is `1 << 5` (was `1 << 2`): use the names, never the numbers
- Removed: `ImPlot3DStyle::LegendPadding` / `LegendInnerPadding` / `LegendSpacing` -> `ImPlot::GetStyle().XXX`
- Removed: `ImPlot3DStyle::PlotPadding` / `LabelPadding` and `ImPlot3DStyleVar_PlotPadding` / `LabelPadding` -> `ImPlot::GetStyle().XXX` and `ImPlotStyleVar_XXX`
- New in 3D: `ImPlotLegendFlags_Outside` / `Sort` / `Reverse` / `NoMenus` and ImPlot's right-click legend menu

```cpp
// Before
ImPlot3D::SetupLegend(ImPlot3DLocation_North, ImPlot3DLegendFlags_Horizontal);
// After
ImPlot3D::SetupLegend(ImPlotLocation_North, ImPlotLegendFlags_Horizontal);
```

#### Ticks and scales
- `ImPlot3DScale_XXX` -> `ImPlotScale_XXX` (`Log10` was 1 and is now 2, `SymLog` was 2 and is now 3: use the names)
- `ImPlot3DFormatter` -> `ImPlotFormatter`, `ImPlot3DTransform` -> `ImPlotTransform`
- `ImPlotScale_Time` is not supported on 3D axes (it asserts)
- Internal API: `ImPlot3DLocator` -> `ImPlotLocator` (pass `false` for `vertical`), `ImPlot3DTick` / `ImPlot3DTicker` -> `ImPlotTick` / `ImPlotTicker`, the tick and math helpers -> `ImPlot::XXX`, `ImRemap01` -> `ImRemap01Safe`, `ImConstrainInf` -> `ImConstrainInf3D`

#### Build options
- `IMPLOT3D_CUSTOM_NUMERIC_TYPES` -> `IMPLOT_CUSTOM_NUMERIC_TYPES` (define it for `implot_items.cpp` and `implot3d_items.cpp` alike)
- `IMPLOT3D_NO_FORCE_INLINE` -> `IMPLOT_NO_FORCE_INLINE`

#### Input map (additive)
- Nothing to change. New `ImPlot3D::GetInputMap()` (rotation buttons) plus `MapInputDefault` / `MapInputReverse`. Pan, fit, menu and zoom are shared with ImPlot's `ImPlot::GetInputMap()`.

#### Behavior changes
- `PlotScatter` without a marker now cycles through markers as in ImPlot (it was always a circle).
- Marker outline and fill follow `MarkerLineColor` / `MarkerFillColor`: an open marker is now `FillAlpha` 0 (or a transparent `MarkerFillColor`).
- The legend is drawn by ImPlot: it opens ImPlot's right-click menu and `Outside` reserves space in the plot layout.
- `ImPlot::HideNextItem` and `ImPlot::GetLastItemColor` work on 3D items; `ImPlot3D::BustItemCache` also busts 2D plots.
- Auto colors: `LegendBorder` follows `PlotBorder`, `LegendText` follows `InlayText` and `AxisGrid` follows `AxisText`, when those are customized.

## ⚠️ Extremely Important Note
Dear ImGui, by default, uses 16-bit indexing, which might cause issues with high-density 3D visualizations such as complex surfaces or meshes. This can lead to assertion failures, data truncation, or visual glitches. To avoid these problems, it's recommended to:

- Option 1: Enable 32-bit indices by uncommenting `#define ImDrawIdx unsigned int` in your ImGui `imconfig.h` file.
- Option 2: Ensure your renderer supports the `ImGuiBackendFlags_RendererHasVtxOffset` flag. Many official ImGui backends already support this functionality.

## 💬 FAQ
#### Why ImPlot3D?
While ImGui excels at building UI, it lacks tools for 3D data visualization. ImPlot3D fills this gap, offering a lightweight, real-time library for 3D plotting, designed with interactivity and ease of use in mind.

Built on top of ImPlot, ImPlot3D provides a similar API and shares ImPlot's style, colormaps, items, legend and input map, making it easy for existing ImPlot users to adopt. It focuses on real-time, application-level 3D visualizations for debugging, simulations, and data analysis, with performance as a priority.

ImPlot is great for 2D visualizations; ImPlot3D extends this power to 3D, offering the same simplicity and speed.

#### Where can I find documentation?
The API for ImPlot3D is thoroughly commented in `implot3d.h`, and a comprehensive demo file, `implot3d_demo.cpp`, showcases all the features. You are encouraged to explore the demo file as it is regularly updated to reflect new functionality. Additionally, if you're familiar with ImPlot, you'll notice many similarities in usage patterns.

#### How is ImPlot3D different from ImPlot?
ImPlot3D is built on ImPlot, so if you're already familiar with ImPlot, you'll feel right at home. However, ImPlot3D is specifically built for 3D visualizations, offering interactive 3D rotations, panning, and scaling.

#### Do I need ImPlot to use ImPlot3D?
Yes. ImPlot3D extends ImPlot and depends on it, so add ImPlot to your project (Dear ImGui and ImPlot are all you need) and create the ImPlot context before the ImPlot3D one.

#### Does ImPlot3D support 2D plots?
While you can rotate the 3D view to align with a 2D plane, ImPlot is far better suited for visualizing 2D data. ImPlot3D is specifically designed for 3D plotting and interaction, so we recommend using ImPlot for all your 2D visualization needs.

#### Can I customize the appearance of plots?
Absolutely. ImPlot3D allows you to modify plot styles, including line colors, thickness, fill opacity, and marker sizes. You can also use colormaps for surfaces and customize axis labels, grid styles, and background colors.

#### Can I export 3D plots to an image?
Not currently. You can use your OS's screen capturing tools to save a plot. ImPlot3D is designed for real-time visualization and interaction, not for creating publication-quality renders. For publication-quality output, consider exporting your data to a dedicated 3D rendering tool.

#### Is ImPlot3D suitable for publication-quality visuals?
ImPlot3D prioritizes interactivity and real-time performance. If you need high-quality visualizations, use ImPlot3D for initial exploration and then switch to tools like [MATLAB](https://www.mathworks.com/products/matlab.html), [matplotlib](https://matplotlib.org/), or [ParaView](https://www.paraview.org/) for the final output.

#### Can I use ImPlot3D with other languages/bindings?
Yes! ImPlot3D can be used with various languages through the following bindings:
- **Python**: [imgui-bundle](https://pypi.org/project/imgui-bundle/)
- **C**: [cimplot3d](https://github.com/cimgui/cimplot3d)
- **Lua**: [LuaJIT-ImGui](https://github.com/sonoro1234/LuaJIT-ImGui)

## 🤝 Contributing
ImPlot3D is a rapidly growing project and we welcome all contributions. Whether you want to share ideas, report bugs, or implement new features, your contribution is welcome! Please see our [CONTRIBUTING.md](CONTRIBUTING.md) file to get started.

## 📄 License
This project is licensed under the MIT License - check [LICENSE](LICENSE) for details.
