#pragma once
#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h>
#include <OpenGL/gl.h>



class Framebuffer
{
private:
    unsigned int m_RendererID;
    unsigned int m_ColorAttachment;
    unsigned int m_NormalAttachment = 0;
    unsigned int m_DepthAttachment = 0;

    int m_Width;
    int m_Height;
    bool m_HasNormalDepth = true;

    GLint m_ColorInternalFormat = GL_RGBA8;
    GLenum m_ColorType = GL_UNSIGNED_BYTE;
public:
    Framebuffer(int width, int height, bool withNormalDepth = true, bool hdrColor = false); // 增加HDR
    ~Framebuffer();

    void Bind();
    void Unbind();

    void Resize(int width, int height);

    unsigned int GetColorAttachment() const;

    unsigned int GetNormalAttachment() const;

    int GetWidth() const;
    int GetHeight() const;
    const unsigned int GetFramebuffer() const;
    unsigned int GetDepthAttachment() const;
    
};

