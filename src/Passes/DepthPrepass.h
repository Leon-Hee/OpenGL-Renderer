#pragma once
#include "../Core/GLInclude.h"
#include "../Renderer/Renderer.h"
#include "../Resources/Shader.h"
#include "RenderPass.h"
#include "../Renderer/RenderQueue.h"



class DepthPrepass : public RenderPass
{
private:
    Renderer& m_Renderer;
    Shader& m_DepthPreShader;
public:
    DepthPrepass(Renderer& renderer, Shader& depthPreShader);
    ~DepthPrepass();

    void Draw(RenderQueue& queue, const glm::mat4& view, const glm::mat4& projection);
    void Execute(FrameContext& frameContext) override;
};


