#pragma once
#include "../Core/GLInclude.h"
#include "../Renderer/RenderPipeline.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/RenderQueue.h"

class Editor
{
private:
    
public:
    Editor();
    ~Editor();

    void Init(GLFWwindow *window);
    void BeginFrame();
    void Draw(RenderPipeline& renderPipeline, float deltaTime, Renderer& renderer, RenderQueue& renderQueue);
    void EndFrame();
    void Shutdown();
};


