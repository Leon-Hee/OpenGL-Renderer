Leon’s Renderer

A lightweight real-time rendering engine built with C++ and OpenGL.

Leon’s Renderer started as an OpenGL learning project and evolved into a small rendering framework focused on real-time rendering, rendering pipeline organization, GPU profiling, and graphics programming fundamentals.

The current v1.0 release provides a modular render pipeline with real-time lighting, shadow mapping, SSAO, post-processing, transparent rendering, and GPU performance profiling.

⸻

Features

Rendering

* Forward rendering pipeline
* Directional, Point, and Spot lights
* Diffuse and specular lighting
* Attenuation and spot-light cutoff
* Normal mapping
* Shadow Mapping
* Screen-space Ambient Occlusion (SSAO)
* Transparent rendering
* Post-processing

Rendering Architecture

* RenderQueue
* RenderPass abstraction
* RenderBatch
* RenderPipeline
* MainPass
* ShadowPass
* SSAOPass
* TransparentPass
* PostProcessPass
* Framebuffer and ScreenQuad
* Material and Shader abstraction
* GPU resource management

GPU Profiling

The renderer includes GPU timing for individual rendering stages using OpenGL timer queries.

The profiling interface provides:

* Shadow GPU time
* Main rendering GPU time
* Transparent rendering GPU time
* SSAO GPU time
* Frame time
* FPS

Profiling data is displayed through an ImGui-based editor interface.

⸻

Rendering Pipeline

The current rendering pipeline is organized into several stages:

                    RenderPipeline
                         │
          ┌──────────────┼──────────────┐
          │              │              │
          ▼              ▼              ▼
      Shadow Batch    Scene Batch   Post Process Batch
          │              │              │
          ▼              ├── MainPass  ├── SSAOPass
      ShadowPass         │             └── PostProcessPass
                         └── TransparentPass

The overall frame flow is:

Shadow Pass
     ↓
Main Scene Rendering
     ↓
Transparent Rendering
     ↓
SSAO
     ↓
Post Processing
     ↓
Screen

⸻

Architecture

The renderer is organized around a lightweight set of rendering abstractions.

Application
    │
    ├── Window
    ├── Camera
    ├── Editor
    │
    └── Renderer
            │
            ├── RenderQueue
            │
            └── RenderPipeline
                    │
                    ├── ShadowPass
                    ├── MainPass
                    ├── TransparentPass
                    ├── SSAOPass
                    └── PostProcessPass

The architecture intentionally avoids excessive abstraction and keeps the rendering flow explicit.

⸻

Technologies

* C++17
* OpenGL 4.1 Core
* GLSL 4.10
* GLFW
* GLM
* Dear ImGui
* CMake

Development Environment

The current development environment is primarily:

* Apple Silicon
* macOS
* OpenGL through Apple’s OpenGL framework

⸻

Controls

Basic camera and editor controls are provided through the application interface.

The ImGui editor provides real-time rendering and profiling information, including FPS, frame time, and GPU timing for individual render passes.

⸻

Screenshots

### Front Sight
![Front Sight](docs/screenshots/Front.jpeg)

### Side Sight
![Side Sight](docs/screenshots/Side.jpeg)

⸻

Project Structure

src/
├── Core/
├── Renderer/
├── Scene/
├── Editor/
└── ...

The project is organized around core application systems, rendering systems, scene components, and editor functionality.

⸻

Building

Requirements

* C++17 compatible compiler
* CMake 3.20+
* OpenGL
* GLFW
* GLM
* Dear ImGui

Build

mkdir build
cd build
cmake ..
cmake --build .

Then run:

./LeonsRenderer

⸻

Project Status

v1.0 — Completed

Leon’s Renderer v1 focuses on establishing a complete and understandable real-time rendering pipeline rather than maximizing feature count.

The v1.0 milestone includes:

* Rendering pipeline architecture
* Real-time lighting
* Normal mapping
* Shadow mapping
* SSAO
* Transparent rendering
* Post processing
* GPU profiling
* ImGui profiling interface

The project is currently considered v1.0 complete.

Future development, if resumed, will be tracked as separate versions rather than modifying the v1.0 milestone.

⸻

Future Directions

Potential future development includes more advanced rendering techniques and larger rendering-system experiments.

Possible directions include:

* Physically Based Rendering
* Image-Based Lighting
* Deferred Rendering
* Advanced shadow techniques
* More advanced GPU profiling
* Vulkan backend
* Scene management
* Editor improvements

These features are intentionally outside the scope of the v1.0 milestone.

⸻

License

This project is primarily developed as a personal graphics programming and rendering research project.