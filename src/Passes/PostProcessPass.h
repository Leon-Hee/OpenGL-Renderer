#pragma once
#include "../Graphics/Framebuffer.h"
#include "../Graphics/ScreenQuad.h"
#include "../Resources/Shader.h"
#include "RenderPass.h"
#include "../Renderer/Renderer.h"


class PostProcessPass : public RenderPass
{
private:
    ScreenQuad& m_ScreenQuad;
    Shader& m_Shader;
    Renderer& m_Renderer;
public:
    PostProcessPass(ScreenQuad& screenquad, Shader& shader, Renderer& renderer);
    ~PostProcessPass();

    void Render(
        unsigned int inputTexture,
        unsigned int targetFramebuffer, 
        int width, 
        int height
    );

    void Execute(FrameContext& frameContext) override;
    bool IsPostEffect() const override {return true;}
};


