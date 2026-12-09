#pragma once
#include "../Graphics/ScreenQuad.h"
#include "../Resources/Shader.h"
#include "../Renderer/Renderer.h"
#include "RenderPass.h"

class TonemapPass : public RenderPass
{
private:
    ScreenQuad& m_ScreenQuad;
    Shader& m_Shader;
    Renderer& m_Renderer;
    float m_Exposure = 1.0f;

public:
    TonemapPass(ScreenQuad& screenquad, Shader& shader, Renderer& renderer);

    void Execute(FrameContext& frame) override;
    bool IsPostEffect() const override { return true; }

    void SetExposure(float exposure) { m_Exposure = exposure; }
    float GetExposure() const { return m_Exposure; }
};