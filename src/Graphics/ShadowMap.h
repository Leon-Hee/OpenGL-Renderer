#pragma once
#include "../Core/GLInclude.h"
class ShadowMap
{
private:
    unsigned int m_Framebuffer;
    unsigned int m_DepthTexture;

    int m_Width;
    int m_Height;
public:
    ShadowMap(int width, int height);
    ~ShadowMap();

    void Bind();
    void Unbind();

    unsigned int GetDepthTexture() const;
    int GetWidth() const;
    int GetHeight() const;
};


