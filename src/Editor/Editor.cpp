#include "Editor.h"
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include <algorithm>
#include <filesystem>

Editor::Editor()
{
}

Editor::~Editor()
{
}

void Editor::Init(GLFWwindow *window)
{
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    io.Fonts->AddFontFromFileTTF(
        "../assets/fonts/NotoSansCJKsc-Regular.ttf",
        18.0f,
        nullptr,
        io.Fonts->GetGlyphRangesChineseFull()
    );
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410");
}

void Editor::BeginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Editor::Draw(
    RenderPipeline& renderPipeline, 
    float deltaTime, Renderer& renderer, 
    RenderQueue& renderQueue, 
    TonemapPass& tonemapPass,
    EnvironmentMap& envMap,
    SceneState& state
)
{
    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const float margin = 20.0f;

    // =========================
    // Main Menu Bar
    // =========================
    ImGui::BeginMainMenuBar();

    if (ImGui::BeginMenu("文件"))
    {
        ImGui::MenuItem("新建");
        ImGui::MenuItem("打开");
        ImGui::MenuItem("保存");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("场景"))
    {
        ImGui::MenuItem("新建场景");
        ImGui::MenuItem("保存场景");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("视图"))
    {
        ImGui::MenuItem("场景层级");
        ImGui::MenuItem("检视器");
        ImGui::MenuItem("统计信息");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("渲染"))
    {
        ImGui::MenuItem("线框模式");
        ImGui::MenuItem("显示网格");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("调试"))
    {
        ImGui::MenuItem("GPU 信息");
        ImGui::MenuItem("渲染统计");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("帮助"))
    {
        ImGui::MenuItem("关于 Leon's Renderer");
        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();


    ImGui::SetNextWindowPos(ImVec2(margin, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(300.0f, 0.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("GPU Profiling");


    ImGui::Text("Frame Time: %.3f ms", deltaTime * 1000.0f);
    ImGui::Text("FPS: %.1f", 1.0f / deltaTime);

    ImGui::Separator();

    ImGui::Text(
        "Shadow: %.3f ms",
        renderPipeline.GetShadowGpuTime()
    );

    ImGui::Text(
    "DepthPre: %.3f ms",
    renderPipeline.GetDepthGPUTime()
    );

    ImGui::Text(
    "Main: %.3f ms",
    renderPipeline.GetMainGpuTime()
    );

    ImGui::Text(
        "Transparent: %.3f ms",
        renderPipeline.GetTransparentGpuTime()
    );

    ImGui::Text(
        "SSAO: %.3f ms",
        renderPipeline.GetSSAOGpuTime()
    );

    ImGui::Text(
        "PostProcess: %.3f ms",
        renderPipeline.GetPostProcessGpuTime()
    );

    ImGui::Separator();

    ImGui::Text(
        "GPU Total: %.3f ms",
        renderPipeline.GetTotalGpuTime()
    );

    ImGui::End();

    const float settingsWidth = std::min(310.0f, std::max(0.0f, displaySize.x - margin * 2.0f));
    ImGui::SetNextWindowPos(
        ImVec2(std::max(margin, displaySize.x - settingsWidth - margin), 50.0f),
        ImGuiCond_FirstUseEver
    );
    ImGui::SetNextWindowSize(ImVec2(settingsWidth, 0.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("Render Settings");

    bool shadow = renderPipeline.IsShadowEnabled();
    if (ImGui::Checkbox("Shadow", &shadow))
    {
        renderPipeline.SetShadowEnabled(shadow);
    }

    bool depPrepass = renderPipeline.IsDepthPreEnabled();
    if (ImGui::Checkbox("DepthPrePass", &depPrepass))
    {
        renderPipeline.SetDepthPreEnabled(depPrepass);
    }

    bool ssao = renderPipeline.IsSSAOEnabled();
    if (ImGui::Checkbox("SSAO", &ssao))
    {
        renderPipeline.SetSSAOEnabled(ssao);
    }

    bool transparent = renderPipeline.IsTransparentEnabled();
    if (ImGui::Checkbox("Transparent", &transparent))
    {
        renderPipeline.SetTransparentEnabled(transparent);
    }

    bool postProcess = renderPipeline.IsPostProcessEnabled();
    if(ImGui::Checkbox("PostProcess", &postProcess))
    {
        renderPipeline.SetPostProcessEnabled(postProcess);
    }

    ImGui::End();

    const float generalWidth = std::min(420.0f, std::max(0.0f, displaySize.x - margin * 2.0f));
    ImGui::SetNextWindowPos(
        ImVec2(
            std::max(margin, displaySize.x - generalWidth - margin),
            std::max(margin, displaySize.y - 360.0f)
        ),
        ImGuiCond_FirstUseEver
    );
    ImGui::SetNextWindowSize(ImVec2(generalWidth, 0.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("General Settings");
    ImGui::SliderFloat("Ambient", &renderer.m_AmbientStrength, 0.0f, 2.0f, "%.3f");
    float exposure = tonemapPass.GetExposure();
    if (ImGui::SliderFloat("Exposure", &exposure, 0.1f, 5.0f))
    {
        tonemapPass.SetExposure(exposure);
    }

    const auto& files = envMap.GetFiles();
    int cur = envMap.GetCurrentIndex();
    std::string curName = cur >= 0 ? std::filesystem::path(files[cur]).filename().string() : "(none)";
    if (ImGui::BeginCombo("Skybox", curName.c_str())) {
        for (int i = 0; i < (int)files.size(); ++i) {
            bool sel = (i == cur);
            if (ImGui::Selectable(std::filesystem::path(files[i]).filename().string().c_str(), sel) && !sel)
                envMap.RequestLoad(files[i]);
            if (sel) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button("Rescan")) envMap.Rescan();

    for (size_t i = 0; i < renderQueue.GetOpaqueItems().size(); ++i)
    {
        Material& mat = renderQueue.GetOpaqueItems()[i].m_Mesh->GetMaterial();   // 注意 Material& 的 &
        ImGui::PushID((int)i);
        ImGui::Text("Object %zu", i);
        ImGui::SliderFloat("Metallic",  &mat.m_Metallic,  0.0f, 1.0f);
        ImGui::SliderFloat("Roughness", &mat.m_Roughness, 0.0f, 1.0f);
        ImGui::PopID();
    }

    ImGui::End();

    DrawScenePanel(state);
}

void Editor::EndFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Editor::Shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}


void Editor::DrawScenePanel(SceneState& s)
{
    ImGui::Begin("Scene");

    // ---- 添加模型 ----
    static int sel = 0;
    if (!s.modelFiles.empty()) {
        sel = std::min(sel, (int)s.modelFiles.size() - 1);
        std::string cur = std::filesystem::path(s.modelFiles[sel]).filename().string();
        if (ImGui::BeginCombo("Model file", cur.c_str())) {
            for (int i = 0; i < (int)s.modelFiles.size(); ++i) {
                std::string n = std::filesystem::path(s.modelFiles[i]).filename().string();
                if (ImGui::Selectable(n.c_str(), i == sel)) sel = i;
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        if (ImGui::Button("Add")) s.AddModel(s.modelFiles[sel]);
    } else {
        ImGui::TextUnformatted("No .obj in assets/models");
    }
    if (ImGui::Button("Rescan models")) {
        s.ScanModels("../assets/model");
    }

    ImGui::Separator();

    // ---- 已有对象 ----
    int removeObj = -1;
    const auto& es = s.shaders.GetEntries();
    for (int i = 0; i < (int)s.objects.size(); ++i) {
        SceneObject& o = *s.objects[i];
        ImGui::PushID(i);
        if (ImGui::TreeNode(o.name.c_str())) {
            if (ImGui::BeginCombo("Shader", es[o.shaderIndex].name.c_str())) {
                for (int k = 0; k < (int)es.size(); ++k) {
                    if (ImGui::Selectable(es[k].name.c_str(), k == o.shaderIndex)) {
                        o.shaderIndex = k;
                        o.model->SetShader(*es[k].shader);
                    }
                }
                ImGui::EndCombo();
            }
            ImGui::DragFloat3("Position", &o.pos.x, 0.02f);
            ImGui::DragFloat3("Rotation", &o.rot.x, 0.5f);
            ImGui::DragFloat("Scale", &o.scale, 0.01f, 0.01f, 20.0f);
            if (ImGui::Button("Delete")) removeObj = i;
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
    if (removeObj >= 0) s.objects.erase(s.objects.begin() + removeObj);

        // ---- 光源 ----
    ImGui::Separator();
    ImGui::TextUnformatted("Lights");

    bool canAdd = s.lights.size() < 8;
    ImGui::BeginDisabled(!canAdd);
    if (ImGui::Button("Add Directional"))
        s.lights.push_back(Light(LightType::Directional,
            glm::vec3(0.0f, 3.0f, 0.0f), glm::vec3(-1.0f, -1.0f, -1.0f),
            glm::vec3(1.0f), 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f));
    ImGui::SameLine();
    if (ImGui::Button("Add Spot"))
        s.lights.push_back(Light(LightType::Spot,
            glm::vec3(1.0f, 2.0f, 1.0f), glm::vec3(-1.0f, -1.0f, -1.0f),
            glm::vec3(1.0f), 1.0f, 1.0f, 0.09f, 0.032f,
            glm::cos(glm::radians(22.5f)), glm::cos(glm::radians(25.5f))));
    ImGui::EndDisabled();

    int removeLight = -1, makeShadow = -1;
    for (int i = 0; i < (int)s.lights.size(); ++i)
    {
        Light& l = s.lights[i];
        bool spot = (l.GetType() == LightType::Spot);
        ImGui::PushID(1000 + i);

        std::string title = "Light " + std::to_string(i)
                          + (spot ? " (Spot)" : " (Directional)")
                          + (i == 0 ? " [shadow]" : "");
        if (ImGui::TreeNode(title.c_str()))
        {
            glm::vec3 pos = l.GetPosition();
            glm::vec3 dir = l.GetDirection();
            glm::vec3 col = l.GetColor();
            float inten = l.GetIntensity();

            if (spot && ImGui::DragFloat3("Position", &pos.x, 0.02f)) l.SetPosition(pos);
            if (ImGui::DragFloat3("Direction", &dir.x, 0.01f) && glm::length(dir) > 1e-4f)
                l.SetDirection(glm::normalize(dir));
            if (ImGui::ColorEdit3("Color", &col.x)) l.SetColor(col);
            if (ImGui::DragFloat("Intensity", &inten, 0.05f, 0.0f, 50.0f)) l.SetIntensity(inten);

            if (spot)
            {
                float in = l.GetInnerDeg(), out = l.GetOuterDeg();
                bool ch = ImGui::SliderFloat("Inner", &in, 1.0f, 80.0f);
                ch |= ImGui::SliderFloat("Outer", &out, 1.0f, 85.0f);
                if (ch) {
                    l.SetSpotAngles(std::min(in, out - 0.5f), out);
                }
            }

            if (i != 0 && ImGui::Button("Make shadow caster")) {
                makeShadow = i;
            }
            ImGui::BeginDisabled(s.lights.size() <= 1);
            ImGui::SameLine();
            if (ImGui::Button("Delete")) {
                removeLight = i;
            }
            ImGui::EndDisabled();
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
    if (makeShadow > 0) {
        std::swap(s.lights[makeShadow], s.lights[0]);
    }
    if (removeLight >= 0) {
        s.lights.erase(s.lights.begin() + removeLight);
    }

    ImGui::End();
}