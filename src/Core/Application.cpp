#include "Application.h"

Camera* Application::s_Camera = nullptr;
RenderPipeline* Application::s_RenderPipeline = nullptr;
bool Application::s_UIMode = false;

void Application::SetRenderPipeline(RenderPipeline* renderPipeline)
{
    s_RenderPipeline = renderPipeline;
}

Application::Application()
{
    if(!glfwInit()) {
        std::cout << "Failed to initiate glfw!" << std::endl;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

Application::~Application()
{
    glfwTerminate();
}


void Application::ProcessCameraInput(Window& window, Camera& camera, float deltaTime)
{
    float cameraSpeed = 2.5f;

    if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.MoveForward(cameraSpeed * deltaTime);
    }

    if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_S) == GLFW_PRESS)
    {
        camera.MoveForward(-cameraSpeed * deltaTime);
    }

    if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_D) == GLFW_PRESS)
    {
        camera.MoveRight(cameraSpeed * deltaTime);
    }

    if (glfwGetKey(window.GetNativeWindow(), GLFW_KEY_A) == GLFW_PRESS)
    {
        camera.MoveRight(-cameraSpeed * deltaTime);
    }
}

void Application::MouseCallBack( // // 通过 GLFW 窗口的 UserPointer 将 Camera 对象绑定到鼠标回调，从而在回调中获取 Camera 并处理鼠标视角。
    GLFWwindow* glfwWindow,
    double xPos,
    double yPos
)
{
    if (s_UIMode) return;
    Camera* camera =
        static_cast<Camera*>(
            glfwGetWindowUserPointer(glfwWindow)
        );

    if (camera)
    {
        camera->ProcessMouseMovement(
            static_cast<float>(xPos),
            static_cast<float>(yPos)
        );
    }
} 

void Application::ProcessInput(Window& window) {
    if(glfwGetKey(window.GetNativeWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        window.SetShouldClose(true);

    }

    static bool s_WasTabPressed = false;
    bool tab = glfwGetKey(window.GetNativeWindow(), GLFW_KEY_E) == GLFW_PRESS;
    if (tab && !s_WasTabPressed)
    {
        s_UIMode = !s_UIMode;
        glfwSetInputMode(
            window.GetNativeWindow(),
            GLFW_CURSOR,
            s_UIMode ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED
        );
        if(!s_UIMode && s_Camera) {
            s_Camera->ResetMouse();
        }
    }
    s_WasTabPressed = tab;
}

void Application::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    if (width == 0 || height == 0)
    {
        return;
    }
    if (s_RenderPipeline)
    {
        s_RenderPipeline->Resize(width, height);
    }
    if (s_Camera)
    {
        s_Camera->SetViewportSize(
            static_cast<float>(width),
            static_cast<float>(height)
        );
    }
}



void Application::SetCamera(Camera* camera)
{
    s_Camera = camera;
}

void Application::Run()
{   
    Window window;
    glfwSetCursorPosCallback(window.GetNativeWindow(), MouseCallBack);
    glfwSetInputMode(
        window.GetNativeWindow(),
        GLFW_CURSOR,
        GLFW_CURSOR_DISABLED
    );


    Renderer renderer;

    renderer.Init();

    Editor editor;

    editor.Init(window.GetNativeWindow());


    int framebufferWidth = 0;
    int framebufferHeight = 0;

    window.GetFrameBufferSize(
        framebufferWidth,
        framebufferHeight
    );

    Camera camera(
        static_cast<float>(framebufferWidth),
        static_cast<float>(framebufferHeight),
        45.0f,
        0.1f,
        100.0f,
        glm::vec3(0.0f, 0.0f, 3.0f),
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glfwSetWindowUserPointer(
        window.GetNativeWindow(),
        &camera
    );


    Shader shader(
        "../assets/shaders/basic.vert",
        "../assets/shaders/basic.frag"
    );

    Shader shadowDepthShader(
        "../assets/shaders/shadow_depth.vert",
        "../assets/shaders/shadow_depth.frag"
    );

    Shader screenShader(
        "../assets/shaders/ScreenQuad.vert",
        "../assets/shaders/ScreenQuad.frag"
    );

    Shader ssaoShader(
        "../assets/shaders/ssao.vert",
        "../assets/shaders/ssao.frag"
    );

    Shader blurShader(
        "../assets/shaders/ssao.vert",
        "../assets/shaders/ssaoBlur.frag"
    );

    Shader postEffectShader(
        "../assets/shaders/ScreenQuad.vert",
        "../assets/shaders/PostEffect.frag"
    );

    Shader equirectShader(
        "../assets/shaders/equirect.vert",
        "../assets/shaders/equirect.frag"
    );

    Shader skyShader(
        "../assets/shaders/skyShader.vert",
        "../assets/shaders/skyShader.frag"
    );

    Shader depthPrepassShader(
        "../assets/shaders/depth_prepass.vert",
        "../assets/shaders/depth_prepass.frag"
    );

    Texture diffuseTexture_window(
        "../assets/textures/window.png", true
    );
    Texture normalTexture_window(
        "../assets/textures/window_normal.jpg"
    );

    Texture diffuseTexture(
        "../assets/textures/WallDiffuse.png", true
    );
    Texture normalTexture(
        "../assets/textures/WallNormal.png"
    );

    Texture diffuseTexture_steel(
        "../assets/textures/steel-diffuse.png", true
    );

    Texture normalTexture_steel(
        "../assets/textures/steel-normal.png"
    );

    Texture ormTexture_steel(
        "../assets/textures/steel-orm.png"
    );

    HDRTexture skyTexture(
        "../assets/textures/hdr/sky_03.hdr"
    );


    Texture whiteTex("../assets/textures/white.png", true);
    Texture flatNormalTex("../assets/textures/flat_normal.png");

    SceneState state;
    state.white = &whiteTex;
    state.flatNormal = &flatNormalTex;
    state.shaders.Add("PBR + IBL", "../assets/shaders/basic.vert", "../assets/shaders/basic.frag");
    state.shaders.Add("Catoon",     "../assets/shaders/basic.vert", "../assets/shaders/Type/catoon.frag");
    state.shaders.Add("Origin", "../assets/shaders/basic.vert", "../assets/shaders/test/test_01.frag");
    state.shaders.Add("Normals",   "../assets/shaders/basic.vert", "../assets/shaders/test/test_02.frag");
    state.shaders.Add("glass",   "../assets/shaders/basic.vert", "../assets/shaders/Type/glass.frag");
    state.shaders.Add("scan",   "../assets/shaders/basic.vert", "../assets/shaders/Type/scan.frag");
    state.lights.push_back(Light(
        LightType::Spot, 
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(-1.0f, -1.0f, -1.0f), 
        glm::vec3(1.0f), 
        1.0f, 
        1.0f, 
        0.09f, 
        0.032f,
        glm::cos(glm::radians(22.5f)),
        glm::cos(glm::radians(25.5f))
    ));
    state.ScanModels("../assets/model");

    

    Material material(
        state.shaders.Get(0),
        diffuseTexture,
        normalTexture
    );

    Material floorMaterial(
        shader,
        diffuseTexture_steel,
        normalTexture_steel,
        &ormTexture_steel
    );

    

    Material windowMaterial(
        shader,
        diffuseTexture_window,
        normalTexture_window
    );

    floorMaterial.SetRenderType(RenderType::Opaque);

    windowMaterial.SetRenderType(RenderType::Transparent);
    material.SetRenderType(RenderType::Opaque);

    Transform transform(
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f)
    );

    Transform transform2(
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f)
    );

    
    Transform floorTransform(
        glm::vec3(0.0f, -0.5f, 0.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f)
    );

    float vertices[] = {

        // Position              UV          Normal          Tangent
        -0.5f, -0.5f, 0.0f,      0.0f, 0.0f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.0f,      1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f,      0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
        0.5f,  0.5f, 0.0f,      1.0f, 1.0f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f, 0.0f
    };
    float floorVertices[] = {

        // Position          UV          Normal          Tangent

        -5.0f, 0.0f, -5.0f,  0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, 0.0f,

        5.0f, 0.0f, -5.0f,  5.0f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, 0.0f,

        -5.0f, 0.0f,  5.0f,  0.0f, 5.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, 0.0f,

        5.0f, 0.0f,  5.0f,  5.0f, 5.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, 0.0f
    };
    


    unsigned int indices[] = {
        0, 1, 2,
        1, 3, 2
    };

    unsigned int floorIndices[] = {
        0, 2, 1,
        1, 2, 3
    };

    CubeMesh cubeMesh;
    EnvironmentMap envMap;
    envMap.Init(cubeMesh, "../assets/textures/hdr");
    envMap.ApplyPending(framebufferWidth, framebufferHeight);   // 首次同步加载，第一帧就有天空
    renderer.SetEnvironmentMap(&envMap);

    VertexBufferLayout floorLayout;

    floorLayout.PushFloat(3);
    floorLayout.PushFloat(2);
    floorLayout.PushFloat(3);
    floorLayout.PushFloat(3);

    Mesh floorMesh(
        floorVertices,
        sizeof(floorVertices),
        floorMaterial,
        floorLayout,
        floorIndices,
        sizeof(floorIndices)
    );

    VertexBufferLayout vertexBufferLayout;
    

    vertexBufferLayout.PushFloat(3);
    vertexBufferLayout.PushFloat(2);
    vertexBufferLayout.PushFloat(3);
    vertexBufferLayout.PushFloat(3);

    Mesh mesh(
        vertices,
        sizeof(vertices),
        material,
        vertexBufferLayout,
        indices,
        sizeof(indices)
    );

    Mesh mesh_2(
        vertices,
        sizeof(vertices),
        windowMaterial,
        vertexBufferLayout,
        indices,
        sizeof(indices)
    );

    
    


    

    renderer.SetClearColor(
        0.2, 0.4, 0.8, 1.0
    );


    RenderQueue queue;
    

    float lastFrame = 0.0f;


    ShadowMap shadowMap(2048, 2048);

    ShadowPass shadowPass(shadowMap, shadowDepthShader, renderer);

    MainPass mainPass(renderer);

    
    
    SetCamera(&camera);

    glfwSetFramebufferSizeCallback(
        window.GetNativeWindow(),
        FramebufferSizeCallback
    );

    ScreenQuad screenQuad;
    
    RenderPipeline renderPipeline(renderer, framebufferWidth, framebufferHeight);
    SetRenderPipeline(&renderPipeline);

    PostProcessPass postProcessPass(screenQuad, postEffectShader, renderer);
    TonemapPass tonemapPass(screenQuad, screenShader, renderer);
    SSAOPass ssaoPass(screenQuad, ssaoShader, renderer, framebufferWidth, framebufferHeight, blurShader);
    TransparentPass transparentPass(renderer);
    SkyPass skyPass(&envMap, &skyShader, &cubeMesh);
    DepthPrepass depthPrepass(renderer, depthPrepassShader);

    auto& shadow = renderPipeline.AddBatch("Shadow", RenderBatchType::Shadow);
    auto& scene = renderPipeline.AddBatch("Scene", RenderBatchType::Scene);
    auto& post = renderPipeline.AddBatch("PostProcess", RenderBatchType::PostProcess);

    shadow.AddPass(shadowPass);
    scene.AddPass(depthPrepass);
    scene.AddPass(mainPass);
    scene.AddPass(skyPass);
    scene.AddPass(transparentPass);
    post.AddPass(ssaoPass);
    post.AddPass(postProcessPass);
    post.AddPass(tonemapPass);
    
 
    while(!window.ShouldClose()) 
    {
        window.PollEvents();
        int fbW, fbH;
        window.GetFrameBufferSize(fbW, fbH);
        envMap.ApplyPending(fbW, fbH);
        ProcessInput(window);

        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if(!s_UIMode){
            ProcessCameraInput(
                window,
                camera,
                deltaTime
            );
        }


        glm::vec3 dir = glm::normalize(state.lights[0].GetDirection());

        // 如果dir接近Y轴就不能使用（0， 1， 0）作为up，否则会NAN
        glm::vec3 up = (glm::abs(dir.y) > 0.99f) ? glm::vec3(0, 0, 1) : glm::vec3(0, 1, 0);

        glm::mat4 lightView(1.0f), lightProj(1.0f);
        if (state.lights[0].GetType() == LightType::Directional)
        {
            glm::vec3 sceneCenter(0.0f);
            float distance = 30.0f;

            // 设置正交投影的半宽和半高
            // 最终覆盖的区域为 [-8, 8] × [-8, 8]
            float orthoSize = 8.0f;
            glm::vec3 lightPos = sceneCenter - dir * distance;
            lightView = glm::lookAt(lightPos, sceneCenter, up);

            // 适用于 Directional Light，因为平行光不存在透视缩放
            lightProj = glm::ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, 1.0f, 60.0f);
        }
        else
        {
            // 获取聚光灯外锥角的余弦值，并通过 acos 还原半角
            // GetOuterCutoff() 返回的是 cos(外锥半角)
            float outerHalfAngle = glm::degrees(glm::acos(state.lights[0].GetOuterCutoff()));

            // 计算阴影相机的 FOV
            // 外锥半角 × 2 得到光锥全角
            // 额外增加 4°，避免光锥边缘超出阴影相机视锥
            // 最大限制为 170°，避免透视投影接近 180° 时产生数值问题
            float shadowFov = glm::min(outerHalfAngle * 2.0f + 4.0f, 170.0f);

            Camera lightCamera(2048.0f, 2048.0f, shadowFov, 1.0f, 100.0f,
                            state.lights[0].GetPosition(), dir, up);
            lightView = lightCamera.GetViewMatrix();
            lightProj = lightCamera.GetProjectionMatrix();
        }
        glm::mat4 lightSpaceMatrix = lightProj * lightView;
        const glm::mat4 view = camera.GetViewMatrix();
        const glm::mat4 projection = camera.GetProjectionMatrix();
        
        DrawContext context{
            view,
            projection,
            lightSpaceMatrix, 
            shadowMap.GetDepthTexture(),
            &state.lights
        };

        
        

        queue.Clear();

        queue.Submit(mesh, transform2);
        queue.Submit(mesh_2, transform);
        queue.Submit(floorMesh, floorTransform);      
        for (auto& o : state.objects) {
            o->transform = Transform(o->pos, o->rot, glm::vec3(o->scale));
            o->model->Submit(queue, o->transform);
        }
     

        editor.BeginFrame(); 

        
        
        renderPipeline.Render(
            queue,
            camera,
            lightSpaceMatrix,
            context
        );
        

        

        editor.Draw(renderPipeline, deltaTime, renderer, queue, tonemapPass, envMap, state);

        editor.EndFrame();

        renderer.EndFrame();

        window.SwapBuffers();
    }

    editor.Shutdown();
}