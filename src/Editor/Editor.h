#pragma once
#include "../Core/GLInclude.h"
#include "../Renderer/RenderPipeline.h"
#include "../Renderer/Renderer.h"

class Editor
{
private:
    
public:
    Editor();
    ~Editor();

    void Init(GLFWwindow *window);
    void BeginFrame();
    void Draw(RenderPipeline& renderPipeline, float deltaTime, Renderer& renderer);
    void EndFrame();
    void Shutdown();
};


