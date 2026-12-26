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

1. Ensure you have a working Dear ImGui environment and add [ImPlot](https://github.com/epezent/implot) to your project. ImPlot3D uses `implot_internal.h` and `implot_items_internal.h`.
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

## ⚠️ Extremely Important Note
By default, Dear ImGui uses 16-bit indices, so anything beyond 65,535 vertices may not be rendered. If parts of a plot or whole plots are missing, try one of these options:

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
