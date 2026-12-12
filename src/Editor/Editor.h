#pragma once
#include "../Core/GLInclude.h"
#include "../Renderer/RenderPipeline.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/RenderQueue.h"
#include "../Passes/TonemapPass.h"
#include "../Graphics/EnvironmentMap.h"

class Editor
{
private:
    
public:
    Editor();
    ~Editor();

    void Init(GLFWwindow *window);
    void BeginFrame();
    void Draw(
        RenderPipeline& renderPipeline, 
        float deltaTime, 
        Renderer& renderer, 
        RenderQueue& renderQueue, 
        TonemapPass& tonemapPass, 
        EnvironmentMap& envMap
    );
    void EndFrame();
    void Shutdown();
};


