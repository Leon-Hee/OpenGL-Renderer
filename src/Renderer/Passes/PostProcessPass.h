#pragma once
#include "../Framebuffer.h"
#include "../ScreenQuad.h"
#include "../Resources/Shader.h"
#include "RenderPass.h"
#include "../Renderer.h"

class PostProcessPass : public RenderPass
{
private:
    Framebuffer& m_Framebuffer;
    ScreenQuad& m_ScreenQuad;
    Shader& m_Shader;
    Renderer& m_Renderer;
public:
    PostProcessPass(Framebuffer& framebuffer, ScreenQuad& screenquad, Shader& shader, Renderer& renderer);
    ~PostProcessPass();

    void Render(unsigned int targetFramebuffer, int width, int height);
};


