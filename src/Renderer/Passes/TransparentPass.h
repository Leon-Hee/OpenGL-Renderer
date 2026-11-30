#pragma once

#include "../RenderQueue.h"
#include "../Renderer.h"
#include "../Camera.h"
#include "../DrawContext.h"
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
};