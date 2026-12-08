#pragma once
#include "../Renderer/RenderQueue.h"
#include "../Renderer/Renderer.h"
#include "../Core/Camera.h"
#include "../Scene/Light.h"
#include "../Renderer/DrawContext.h"
#include <iostream>
#include "RenderPass.h"

class MainPass : public RenderPass
{
private:
    Renderer& m_Renderer;
public:
    MainPass(Renderer& renderer);
    ~MainPass();
    void Render(RenderQueue& queue, Camera& camera, const DrawContext& context);
    void Execute(FrameContext& frameContext) override;
};

