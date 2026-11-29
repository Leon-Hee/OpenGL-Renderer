#pragma once
#include "RenderQueue.h"
#include "Renderer.h"
#include "Camera.h"
#include "Light.h"
#include "DrawContext.h"
#include <iostream>
#include "../Renderer/Passes/RenderPass.h"

class MainPass : public RenderPass
{
private:
    Renderer& m_Renderer;
public:
    MainPass(Renderer& renderer);
    ~MainPass();
    void Render(RenderQueue& queue, Camera& camera, const DrawContext& context);
};

