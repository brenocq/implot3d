cmake_minimum_required(VERSION 3.10)
project(ImPlot3DExample LANGUAGES CXX C)

option(IMPLOT3D_STRICT_WARNINGS "Enable strict compiler warnings for ImPlot3D" OFF)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)

# Setup OpenGL
cmake_policy(SET CMP0072 NEW) # Pefer GLVND over legacy GL libraries
find_package(OpenGL REQUIRED)

# Setup GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY "https://github.com/glfw/glfw"
    GIT_TAG "3.3.8"
    GIT_PROGRESS TRUE
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

# Setup ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY "https://github.com/ocornut/imgui"
    GIT_TAG "v1.93.0"
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(imgui)
set(IMGUI_SOURCE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
	${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
	${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
add_library(imgui STATIC ${IMGUI_SOURCE})
target_include_directories(imgui PUBLIC "${imgui_SOURCE_DIR};${imgui_SOURCE_DIR}/backends/")
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# Setup ImPlot
FetchContent_Declare(
    implot
    GIT_REPOSITORY "https://github.com/epezent/implot"
    # Pin the shared item and axis helpers until ImPlot v1.2 is released.
    GIT_TAG "4dbf8a5855cc7bee43b2643715fbfe1fdfb03434"
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(implot)
set(IMPLOT_SOURCE
    ${implot_SOURCE_DIR}/implot.cpp
    ${implot_SOURCE_DIR}/implot_demo.cpp
    ${implot_SOURCE_DIR}/implot_items.cpp
)
add_library(implot STATIC ${IMPLOT_SOURCE})
target_include_directories(implot PUBLIC ${implot_SOURCE_DIR})
target_link_libraries(implot PUBLIC imgui)

# Setup ImPlot3D
# The ImPlot3D sources to build, this repository by default. The digest CI job builds the PR base by pointing this at a checkout of it.
set(IMPLOT3D_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.." CACHE PATH "Directory with the ImPlot3D sources")
set(IMPLOT3D_SOURCE_DIR ${IMPLOT3D_DIR})
set(IMPLOT3D_SOURCE
    ${IMPLOT3D_SOURCE_DIR}/implot3d.cpp
    ${IMPLOT3D_SOURCE_DIR}/implot3d_demo.cpp
    ${IMPLOT3D_SOURCE_DIR}/implot3d_items.cpp
    ${IMPLOT3D_SOURCE_DIR}/implot3d_meshes.cpp
)
add_library(implot3d STATIC ${IMPLOT3D_SOURCE})
target_include_directories(implot3d PUBLIC ${IMPLOT3D_SOURCE_DIR})
target_link_libraries(implot3d PUBLIC implot)
if(IMPLOT3D_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(implot3d PRIVATE /W4 /WX)
    else()
        target_compile_options(implot3d PRIVATE -Wall -Wextra -Werror)
    endif()
endif()

# Add the executable
set(EXAMPLE_SOURCE
    main.cpp
)
add_executable(example ${EXAMPLE_SOURCE})
target_link_libraries(example PRIVATE implot implot3d)

# Silence OpenGL deprecation warnings on macOS
if(APPLE)
    target_compile_definitions(example PRIVATE GL_SILENCE_DEPRECATION)
endif()

# Verification tools (CI only, Linux and macOS): the draw-data digest, see ../.github/digest_implot3d.cpp.
# digest_time.c replaces time() so that a demo that reads the clock draws the same frame on every run.
option(IMPLOT3D_BUILD_VERIFY_TOOLS "Build digest_implot3d" OFF)
if(IMPLOT3D_BUILD_VERIFY_TOOLS)
    add_executable(digest_implot3d ../.github/digest_implot3d.cpp ../.github/digest_time.c)
    target_link_libraries(digest_implot3d PRIVATE implot3d)
    add_executable(verify_index_chunks ../.github/verify_index_chunks.cpp)
    target_link_libraries(verify_index_chunks PRIVATE implot3d)
    add_executable(verify_plots ../.github/verify_plots.cpp)
    target_link_libraries(verify_plots PRIVATE implot3d)
    option(IMPLOT3D_VERIFY_PAIRED_LEGEND "Exercise legend helpers with a patched ImPlot checkout" OFF)
    if(IMPLOT3D_VERIFY_PAIRED_LEGEND)
        if(NOT FETCHCONTENT_SOURCE_DIR_IMPLOT)
            message(FATAL_ERROR "Set FETCHCONTENT_SOURCE_DIR_IMPLOT to a checkout with the 3D legend fix")
        endif()
        target_compile_definitions(verify_plots PRIVATE IMPLOT3D_VERIFY_PAIRED_LEGEND)
    endif()
    add_executable(verify_colors ../.github/verify_colors.cpp)
    target_link_libraries(verify_colors PRIVATE implot3d)
endif()
