#pragma once
#include "GLFW/glfw3.h"
#include "../Renderer/RenderPipeline.h"

class Editor
{
private:
    
public:
    Editor();
    ~Editor();

    void Init(GLFWwindow *window);
    void BeginFrame();
    void Draw(RenderPipeline& renderPipeline, float deltaTime);
    void EndFrame();
    void Shutdown();
};


