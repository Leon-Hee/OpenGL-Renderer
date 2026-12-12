#include "Framebuffer.h"
#include <iostream>

Framebuffer::Framebuffer(int width, int height, bool withNormalDepth, bool hdrColor)
    : m_Width(width),
      m_Height(height),
      m_HasNormalDepth(withNormalDepth),
      m_ColorInternalFormat(hdrColor ? GL_RGBA16F : GL_RGB8),
      m_ColorType(hdrColor ? GL_FLOAT : GL_UNSIGNED_BYTE)
{
    glGenFramebuffers(1, &m_RendererID);
    Bind();
    glGenTextures(1, &m_ColorAttachment);
    glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
    glTexImage2D(GL_TEXTURE_2D, 0, m_ColorInternalFormat, m_Width, m_Height, 0, GL_RGBA, m_ColorType, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {
        1.0f,
        1.0f,
        1.0f,
        1.0f
    };
    glTexParameterfv(
        GL_TEXTURE_2D,
        GL_TEXTURE_BORDER_COLOR,
        borderColor
    );
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorAttachment, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    if(m_HasNormalDepth) {
        glGenTextures(1, &m_NormalAttachment);
        glBindTexture(GL_TEXTURE_2D, m_NormalAttachment);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA16F,
            m_Width,
            m_Height,
            0,
            GL_RGBA,
            GL_FLOAT,
            nullptr
        );
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_COLOR_ATTACHMENT1,
            GL_TEXTURE_2D,
            m_NormalAttachment,
            0
        );

        GLenum drawBuffers[] = {
            GL_COLOR_ATTACHMENT0,
            GL_COLOR_ATTACHMENT1
        };
        glDrawBuffers(2, drawBuffers); // 本次渲染同时输出到这两个 color attachment

        glGenTextures(1, &m_DepthAttachment);
        glBindTexture(GL_TEXTURE_2D, m_DepthAttachment);
        glTexImage2D(
            GL_TEXTURE_2D, 
            0, 
            GL_DEPTH_COMPONENT24, 
            m_Width, m_Height, 
            0, 
            GL_DEPTH_COMPONENT, 
            GL_FLOAT, 
            nullptr
        );
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

        glTexParameterfv(
            GL_TEXTURE_2D,
            GL_TEXTURE_BORDER_COLOR,
            borderColor
        );
        glFramebufferTexture2D(
            GL_FRAMEBUFFER, 
            GL_DEPTH_ATTACHMENT, 
            GL_TEXTURE_2D, 
            m_DepthAttachment, 
            0
        );
    } else {
        GLenum drawBuffers[] = { GL_COLOR_ATTACHMENT0 };
        glDrawBuffers(1, drawBuffers);
    }

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "Framebuffer is not complete! Status: "
                << std::hex << status
                << std::dec << std::endl;
    }

    Unbind();
    
}

Framebuffer::~Framebuffer()
{
    glDeleteFramebuffers(1, &m_RendererID);
    glDeleteTextures(1, &m_ColorAttachment);
    glDeleteTextures(1, &m_DepthAttachment);
    glDeleteTextures(1, &m_NormalAttachment);
}

void Framebuffer::Bind() 
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);
}

void Framebuffer::Unbind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

unsigned int Framebuffer::GetColorAttachment() const
{
    return m_ColorAttachment;
}

void Framebuffer::Resize(int width, int height)
{
    if (width <= 0 || height <= 0)
    {
        return;
    }
    m_Width = width;
    m_Height = height;

    glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        m_ColorInternalFormat,
        m_Width,
        m_Height,
        0,
        GL_RGBA,
        m_ColorType,
        nullptr
    );

    if(m_HasNormalDepth) 
    {
        glBindTexture(GL_TEXTURE_2D, m_NormalAttachment);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA16F,
            m_Width,
            m_Height,
            0,
            GL_RGBA,
            GL_FLOAT,
            nullptr
        );

        glBindTexture(GL_TEXTURE_2D, m_DepthAttachment);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_DEPTH_COMPONENT24,
            m_Width,
            m_Height,
            0,
            GL_DEPTH_COMPONENT,
            GL_FLOAT,
            nullptr
        );
    }

    glBindTexture(GL_TEXTURE_2D, 0);

}

int Framebuffer::GetWidth() const
{
    return m_Width;
}

int Framebuffer::GetHeight() const
{
    return m_Height;
}

const unsigned int Framebuffer::GetFramebuffer() const
{
    return m_RendererID;
}

unsigned int Framebuffer::GetNormalAttachment() const
{
    return m_NormalAttachment;
}

unsigned int Framebuffer::GetDepthAttachment() const
{
    return m_DepthAttachment;
}
