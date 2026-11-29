#pragma once
#include "../Framebuffer.h"
#include "../ScreenQuad.h"
#include "../Resources/Shader.h"
#include "RenderPass.h"

class PostProcessPass : public RenderPass
{
private:
    Framebuffer& m_Framebuffer;
    ScreenQuad& m_ScreenQuad;
    Shader& m_Shader;
public:
    PostProcessPass(Framebuffer& framebuffer, ScreenQuad& screenquad, Shader& shader);
    ~PostProcessPass();

    void Render(unsigned int targetFramebuffer);
};


