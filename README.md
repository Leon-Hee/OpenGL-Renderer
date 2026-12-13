# Leon's Renderer

[English](#english) · [简体中文](#简体中文)

A real-time 3D renderer and interactive scene editor built with C++17 and OpenGL 4.1. The project is a hands-on implementation of physically based rendering (PBR), image-based lighting (IBL), and a modular multi-pass rendering pipeline.

## English

### Overview

Leon's Renderer renders a small editable scene with direct lights, environment lighting, materials, shadows, ambient occlusion, transparency, and post-processing. Its Dear ImGui editor exposes scene and rendering parameters while the application is running. The included docs/screenshots document several rendering experiments and editor controls.

### docs/Screenshots

**Renderer and editor.** The editor exposes render-pass toggles, GPU timings, model transforms, shader selection, and per-object material parameters.

![Interactive renderer editor](docs/screenshots/diff_shaders.png)

**Metallic and roughness response.** The first image shows the high-metallic, low-roughness result. Compare with the high-roughness image to see the broader, less defined specular response.

| Metallic 1.0, roughness 0.0 | Roughness 1.0 |
|---|---|
| ![Metallic 1.0](docs/screenshots/metallic_10.png) | ![Roughness 1.0](docs/screenshots/roughness_00.png) |

**ORM material.** Packed ORM textures are accepted. The current shader uses the green channel for roughness and the blue channel for metallic response. The red occlusion channel is loaded but is not applied to shading.

![ORM metallic roughness material](docs/screenshots/orm_metallic_roughness.png)

**Environment lighting and multiple lights.** The environment map affects sky appearance and image-based lighting. The editor can add directional and spot lights and adjust their properties at runtime.

| Environment map | Multiple lights |
|---|---|
| ![Environment map comparison](docs/screenshots/sky_diff.png) | ![Multiple lights](docs/screenshots/multi_light.png) |

### Features

- **PBR direct lighting** using the Cook–Torrance microfacet BRDF, GGX normal distribution, Smith geometry term, and Schlick Fresnel approximation.
- **Metallic/roughness materials** with diffuse and normal maps, tangent-space normal mapping, and optional packed ORM textures.
- **Image-based lighting** with equirectangular HDR-to-cubemap conversion, diffuse irradiance convolution, GGX-prefiltered specular environment maps, and a BRDF integration lookup table.
- **Runtime environment selection** from HDR files found under `assets/textures/hdr/`, with a rescan control in the editor.
- **Lighting** with directional and spot lights, up to eight lights in the editor. The first light is the active shadow caster.
- **Multi-pass rendering** with shadow, opaque scene, sky, transparent, SSAO, post-processing, and tone-mapping passes.
- **Shadow mapping** with a 2048 × 2048 depth map for the active shadow-casting light.
- **SSAO** with a generated hemisphere sample kernel and blur pass.
- **Interactive editor** for model loading, object transforms, shader selection, light configuration, material parameters, exposure, ambient strength, skybox selection, render-pass toggles, and GPU profiling.
- **OBJ model loading** via tinyobjloader, including per-material meshes and generated tangents.
- **Shader modes** registered by the application include `PBR + IBL`, `Catoon`, `Origin`, `Normals`, `glass`, and `scan`.

### Requirements

- macOS or Windows
- CMake 3.20 or newer
- A C++17 compiler
- An OpenGL 4.1-capable graphics context

The repository bundles GLFW binaries for macOS and Windows, plus GLM, Dear ImGui, glad (Windows), stb_image, and tinyobjloader. No package-manager download is needed for these bundled dependencies.

### Build and run

Run commands from the repository root. The application uses relative asset paths, so launch it with `build/` as the working directory.

#### macOS

```bash
cmake -S . -B build
cmake --build build --config RelWithDebInfo
cd build
./LeonsRenderer
```

#### Windows with Visual Studio 2022

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config RelWithDebInfo
cd build
.\RelWithDebInfo\LeonsRenderer.exe
.\LeonsRenderer.exe
```

The CMake configuration selects the platform-specific GLFW library and links the system OpenGL library. On Windows, it copies `glfw3.dll` beside the executable after building.

### Controls

| Input | Action |
|---|---|
| `W` / `A` / `S` / `D` | Move the camera |
| Mouse movement | Look around while camera control is active |
| `E` | Toggle between camera control and UI interaction |
| `Esc` | Close the application |

When UI mode is active, the cursor is available for interacting with the ImGui panels. Press `E` again to capture the cursor for camera movement.

### Editor guide

- **Scene panel:** rescan the model directory, select an OBJ file, add it, change its shader, edit position/rotation/scale, or delete it.
- **Lights:** add directional or spot lights up to the eight-light limit. Edit color, intensity, direction, and spot parameters. Promote a light to the shadow-casting slot or remove a light.
- **Render Settings:** enable or disable shadows, SSAO, transparency, and post-processing.
- **General Settings:** adjust ambient strength and exposure, choose a skybox, rescan HDR files, and edit metallic and roughness values for rendered objects.
- **GPU Profiling:** inspect frame time, FPS, per-pass timings, and the reported GPU total.

The menu bar includes File, Scene, View, Render, Debug, and Help menus. Some entries are currently visual menu items and do not yet implement file or scene persistence.

### Assets and directory layout

```text
assets/
  model/                 OBJ models discovered recursively by the editor
  shaders/               GLSL vertex and fragment shaders
  textures/              Material maps and fallback textures
    hdr/                 Optional .hdr environment maps
src/
  Core/                  Application, window, and camera
  Editor/                Dear ImGui editor
  Graphics/              Framebuffers, environment maps, shadow maps
  Passes/                Render-pass implementations
  Renderer/              Render queue, batches, and pipeline
  Resources/              Meshes, materials, models, shaders, textures
  Scene/                  Scene objects, transforms, and lights
docs/
  docs/screenshots/           Feature docs/screenshots used in this README
```

The runtime expects to be launched from `build/` and resolves assets using paths such as `../assets/...`.

#### Adding models

Place OBJ files under `assets/model/`. The editor scans this directory recursively and lists files with the `.obj` extension. Keep any accompanying MTL file and texture files at paths referenced by the OBJ/MTL data. Use **Rescan models** in the Scene panel after adding files.

#### Adding HDR environments

Place `.hdr` environment files under `assets/textures/hdr/`. Use the **Rescan** button beside the Skybox selector, then choose an environment. Environment processing builds the cubemap, diffuse irradiance, specular prefilter mip levels, and BRDF integration data used for IBL.

The source also constructs an initial HDR texture from `assets/textures/hdr/sky_03.hdr`. Ensure that file exists when running the checked-in startup scene, or update the startup asset path if using a different environment file.

#### Material textures

The sample scene references diffuse, normal, and ORM textures from `assets/textures/`. `assets/textures/white.png` and `assets/textures/flat_normal.png` are fallback maps used when loading OBJ models without corresponding material maps. ORM textures use green for roughness and blue for metallic response in the current shader. The red occlusion channel is not currently applied to shading.

### Rendering pipeline

The pipeline organizes work into shadow, scene, and post-process batches. The scene batch renders opaque geometry, sky, and transparent objects. SSAO is applied as a screen-space pass. The post-process stage contains the tone-mapping pass and can be toggled in the editor. GPU timer queries report timings for the principal passes.

### Current limitations

- Shadow mapping supports the first directional or spot light only. Point-light shadows are not implemented.
- Environment-map IBL represents the environment and does not capture reflections of other scene objects.
- Transparent materials do not currently use alpha testing.
- The loader supports OBJ models. glTF loading is not implemented.
- The sample scene and relative asset paths assume execution from the build directory.
- The source README reports a possible sky darkening after resizing and occasional stray triangles on some OBJ files. These behaviors have not been independently characterized in this documentation.

### Third-party libraries and references

- GLFW for windowing and input
- GLM for vector and matrix math
- Dear ImGui for the runtime editor
- glad for Windows OpenGL function loading
- stb_image for image loading
- tinyobjloader for OBJ loading
- LearnOpenGL PBR and IBL chapters
- Brian Karis, *Real Shading in Unreal Engine 4*, for the split-sum IBL approximation
- Poly Haven HDR environments, where applicable to the included environment assets

See the individual dependency licenses and the repository's [LICENSE](../LICENSE) for license terms.

---

## 简体中文

### 项目简介

Leon's Renderer 是一个使用 C++17 和 OpenGL 4.1 编写的实时三维渲染器与交互式场景编辑器。项目实现了基于物理的渲染（PBR）、基于图像的光照（IBL）和模块化多阶段渲染管线，适合研究实时渲染中的材质、光照与后处理流程。

程序可以渲染并编辑包含模型、直接光源、环境光照、阴影、环境光遮蔽、透明物体和后处理的场景。运行时编辑器基于 Dear ImGui，可直接调整场景和渲染参数。本文档中的截图展示了材质对比、HDR 环境和编辑器功能。

### 项目截图

**渲染画面与编辑器。** 编辑器提供渲染阶段开关、GPU 耗时、模型变换、着色器选择以及逐物体材质参数。

![交互式渲染器编辑器](docs/screenshots/diff_shaders.png)

**金属度和粗糙度效果。** 第一张图展示较高金属度、较低粗糙度的效果。与高粗糙度图对比，可以观察到镜面高光从清晰集中变得更宽、更模糊。

| 金属度 1.0，粗糙度 0.0 | 粗糙度 1.0 |
|---|---|
| ![金属度 1.0](docs/screenshots/metallic_10.png) | ![粗糙度 1.0](docs/screenshots/roughness_00.png) |

**ORM 材质贴图。** 项目可以读取打包的 ORM 贴图。当前着色器使用绿色通道控制粗糙度、蓝色通道控制金属度，红色遮蔽通道虽会加载但尚未参与着色计算。

![ORM 金属度粗糙度材质](docs/screenshots/orm_metallic_roughness.png)

**环境光照与多光源。** 环境贴图会影响天空外观和基于图像的光照。可在编辑器运行时添加方向光、聚光灯并调整属性。

| 环境贴图 | 多光源 |
|---|---|
| ![环境贴图对比](docs/screenshots/sky_diff.png) | ![多光源](docs/screenshots/multi_light.png) |

### 功能特性

- **PBR 直接光照**：采用 Cook–Torrance 微表面 BRDF，包括 GGX 法线分布、Smith 几何遮蔽项和 Schlick 菲涅耳近似。
- **金属度/粗糙度材质**：支持漫反射贴图、法线贴图、切线空间法线映射和可选的 ORM 打包贴图。
- **基于图像的光照**：支持将等距柱状 HDR 图转换为立方体贴图，生成漫反射辐照度贴图、GGX 预滤波镜面环境贴图以及 BRDF 积分查找表。
- **运行时切换环境**：从 `assets/textures/hdr/` 中扫描 HDR 文件，并在编辑器中重新扫描和切换。
- **多光源**：编辑器最多支持八个方向光和聚光灯。第一个光源作为当前阴影光源。
- **多阶段渲染管线**：包含阴影、不透明场景、天空、透明物体、SSAO、后处理和色调映射阶段。
- **阴影映射**：为当前阴影光源生成 2048 × 2048 深度贴图。
- **SSAO**：使用生成的半球采样核和模糊阶段实现屏幕空间环境光遮蔽。
- **交互式编辑器**：运行时管理模型、物体变换、着色器、光源、材质参数、曝光、环境亮度、天空盒、渲染阶段开关和 GPU 性能数据。
- **OBJ 模型加载**：通过 tinyobjloader 加载 OBJ，按材质组织网格并生成切线。
- **着色器模式**：程序注册了 `PBR + IBL`、`Catoon`、`Origin`、`Normals`、`glass` 和 `scan` 等模式。

### 环境要求

- macOS 或 Windows
- CMake 3.20 或更高版本
- 支持 C++17 的编译器
- 支持 OpenGL 4.1 的图形环境

仓库已包含 macOS 和 Windows 版本的 GLFW 二进制库，以及 GLM、Dear ImGui、stb_image、tinyobjloader 和 Windows 平台使用的 glad。上述依赖无需通过包管理器下载。

### 编译和运行

请在仓库根目录执行命令。程序使用相对资源路径，因此运行时工作目录需要设为 `build/`。

#### macOS

```bash
cmake -S . -B build
cmake --build build --config RelWithDebInfo
cd build
./LeonsRenderer
```

#### Windows（Visual Studio 2022）

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config RelWithDebInfo
cd build
.\RelWithDebInfo\LeonsRenderer.exe
```

CMake 会根据平台选择对应的 GLFW 库，并链接系统 OpenGL 库。Windows 构建完成后会将 `glfw3.dll` 复制到可执行文件所在目录。

### 操作方式

| 输入 | 操作 |
|---|---|
| `W` / `A` / `S` / `D` | 移动摄像机 |
| 鼠标移动 | 摄像机控制模式下调整视角 |
| `E` | 在摄像机控制和 UI 交互模式间切换 |
| `Esc` | 关闭程序 |

UI 模式下鼠标指针可用于操作 ImGui 面板。再次按 `E` 可切换回摄像机模式并捕获鼠标。

### 编辑器说明

- **Scene 面板**：重新扫描模型目录、选择并添加 OBJ、切换着色器、编辑位置/旋转/缩放或删除物体。
- **Lights 区域**：最多添加八个方向光或聚光灯。可编辑颜色、强度、方向和聚光参数，也可将某个光源设为阴影光源或删除光源。
- **Render Settings 面板**：启用或关闭阴影、SSAO、透明物体和后处理。
- **General Settings 面板**：调节环境光强度和曝光，选择天空盒、重新扫描 HDR 文件，并编辑渲染物体的金属度和粗糙度。
- **GPU Profiling 面板**：查看帧耗时、FPS、各渲染阶段耗时和 GPU 总耗时。

菜单栏包含文件、场景、视图、渲染、调试和帮助菜单。当前部分菜单项仅显示界面，文件或场景持久化功能尚未实现。

### 资源目录和资源添加

```text
assets/
  model/                 编辑器递归扫描的 OBJ 模型目录
  shaders/               GLSL 顶点与片段着色器
  textures/              材质贴图和兜底贴图
    hdr/                 可选的 .hdr 环境贴图
src/
  Core/                  应用、窗口和摄像机
  Editor/                Dear ImGui 编辑器
  Graphics/              帧缓冲、环境贴图和阴影贴图
  Passes/                各渲染阶段实现
  Renderer/              渲染队列、批次和管线
  Resources/              网格、材质、模型、着色器和纹理
  Scene/                  场景物体、变换和光源
docs/
  docs/screenshots/           本文档引用的项目截图
```

程序需要从 `build/` 目录启动，并通过 `../assets/...` 等相对路径读取资源。

#### 添加模型

将 OBJ 文件放入 `assets/model/`。编辑器会递归扫描该目录，并列出扩展名为 `.obj` 的文件。若模型依赖 MTL 材质文件或纹理，请保持 OBJ/MTL 中引用的相对路径有效。添加文件后，在 Scene 面板点击 **Rescan models**。

#### 添加 HDR 环境

将 `.hdr` 文件放入 `assets/textures/hdr/`。点击 Skybox 选择框旁边的 **Rescan**，然后选择环境。程序会处理立方体环境贴图、漫反射辐照度、不同粗糙度等级的镜面预滤波贴图和 BRDF 积分数据，供 IBL 使用。

源码还会在启动场景时读取 `assets/textures/hdr/sky_03.hdr`。运行当前启动场景时需要提供该文件，或在源码中将启动资源路径改为现有环境文件。

#### 材质贴图

示例场景会从 `assets/textures/` 读取漫反射、法线和 ORM 贴图。加载 OBJ 时，如果模型未提供对应材质贴图，`assets/textures/white.png` 和 `assets/textures/flat_normal.png` 会作为兜底资源使用。当前着色器使用 ORM 贴图的绿色通道控制粗糙度、蓝色通道控制金属度；红色遮蔽通道尚未参与着色计算。

### 渲染管线

管线将工作组织为阴影、场景和后处理批次。场景批次绘制不透明几何体、天空和透明物体。SSAO 作为屏幕空间阶段应用。后处理批次包含色调映射，并可在编辑器中开关。GPU timer query 会统计主要渲染阶段的耗时。

### 当前限制

- 阴影映射仅支持第一个方向光或聚光灯，暂不支持点光源阴影。
- 环境贴图 IBL 表示的是环境本身，不包含场景其他物体的实时反射。
- 透明材质目前没有 alpha testing。
- 模型加载器支持 OBJ，尚未实现 glTF 加载。
- 示例场景和相对资源路径默认从 build 目录运行。
- 项目原 README 提到窗口尺寸变化后天空可能变暗，以及部分 OBJ 模型可能出现零散三角形。这些现象尚未在本文档中独立验证。

### 第三方库与参考资料

- GLFW：窗口与输入
- GLM：向量和矩阵运算
- Dear ImGui：运行时编辑器
- glad：Windows OpenGL 函数加载
- stb_image：图像加载
- tinyobjloader：OBJ 模型加载
- LearnOpenGL 的 PBR 与 IBL 章节
- Brian Karis, *Real Shading in Unreal Engine 4*：split-sum IBL 近似
- Poly Haven HDR 环境贴图（如相关环境资源随项目提供）

第三方库请遵循各自附带的许可证。项目许可证见 [LICENSE](../LICENSE)。
