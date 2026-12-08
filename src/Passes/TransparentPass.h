#pragma once

#include "../Renderer/RenderQueue.h"
#include "../Renderer/Renderer.h"
#include "../Core/Camera.h"
#include "../Renderer/DrawContext.h"
#include "RenderPass.h"

class TransparentPass : public RenderPass
{
private:
    Renderer& m_Renderer;

public:
    TransparentPass(Renderer& renderer);
    ~TransparentPass();

    void Render(
        RenderQueue& queue,
        Camera& camera,
        const DrawContext& context
    );

    void Execute(FrameContext& frameContext) override;
};