#include <iostream>
#include "GLInclude.h"
#include "Window.h"
#include "../Renderer/Renderer.h"
#include "../Resources/VertexBuffer.h"
#include "../Resources/VertexArray.h"
#include "../Editor/Editor.h"
#include "../Scene/Scene.h"
#include "../Resources/Shader.h"
#include "../Resources/Texture.h"
#include "../Resources/Material.h"
#include "../Resources/Mesh.h"
#include "../Core/Camera.h"
#include "../Scene/Transform.h"
#include "../Renderer/RenderQueue.h"
#include "../Graphics/ShadowMap.h"
#include "../Passes/ShadowPass.h"
#include "../Passes/MainPass.h"
#include "../Graphics/Framebuffer.h"
#include "../Graphics/ScreenQuad.h"
#include "../Passes/PostProcessPass.h"
#include "../Renderer/RenderPipeline.h"
#include "../Renderer/RenderBatchType.h"
#include "../Renderer/RenderBatch.h"
#include "../Passes/SSAOPass.h"
#include "../Passes/TonemapPass.h"
#include "../Graphics/HDRTexture.h"
#include "../Resources/CubeMesh.h"
#include "../Graphics/EnvironmentMap.h"
#include "../Passes/SkyPass.h"
#include "../Resources/ShaderLibrary.h"
#include "../Resources/Model.h"
#include "../Scene/SceneState.h"
#include "../Passes/DepthPrepass.h"



class Application
{
private:
    static RenderPipeline* s_RenderPipeline;
    static Camera* s_Camera;
    static bool s_UIMode;
    
public:
    Application();
    ~Application();

    void Run();
    void ProcessCameraInput(Window& window, Camera& camera, float deltaTime);
    static void MouseCallBack(GLFWwindow* glfwWindow, double xPos, double yPos);
    void ProcessInput(Window& window);

    static void SetCamera(Camera* camera);

    static void FramebufferSizeCallback(
        GLFWwindow* window,
        int width,
        int height
    );
    void SetRenderPipeline(RenderPipeline* renderPipeline);

};

