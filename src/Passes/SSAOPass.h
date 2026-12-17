#pragma once

#include "../Graphics/Framebuffer.h"
#include "../Graphics/ScreenQuad.h"
#include "../Resources/Shader.h"
#include "RenderPass.h"
#include "../Renderer/Renderer.h"
#include "FrameContext.h"
#include "../Passes/SSAOPass.h"
#include <vector>

class SSAOPass : public RenderPass
{
private:
    ScreenQuad& m_ScreenQuad;
    Shader& m_Shader;
    Renderer& m_Renderer;
    Framebuffer m_Framebuffer;
    Shader& m_BlurShader;
    Framebuffer m_AOFramebuffer;
    std::vector<glm::vec3> m_SampleKernel;
    void GenerateKernel();

    unsigned int m_NoiseTexture;
    void GenerateNoiseTexture();
public:
    SSAOPass(
        ScreenQuad& screenquad,
        Shader& shader,
        Renderer& renderer,
        int width,
        int height,
        Shader& blurShader
    );

    ~SSAOPass();

    void Render(
        unsigned int colorTexture,
        unsigned int depthTexture,
        unsigned int normalTexture,
        const glm::mat4& projection,
        const glm::mat4& view,
        int width,
        int height
    );

    unsigned int GetOutputTexture();
    unsigned int GetOutputFramebuffer() const;
    void OnResize(int width, int height) override;
    void Execute(FrameContext& frameContext) override;
};