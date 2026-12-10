#include "HDRTexture.h"
#include "../../third_party/stb/stb_image.h"

HDRTexture::HDRTexture(const std::string& path)
{
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;

    // 强制加载为 RGB 三通道浮点数据
    float* data = stbi_loadf(
        path.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    if (!data)
    {
        std::cout << "Failed to load HDR texture: " << path << std::endl;
        std::cout << "Reason: " << stbi_failure_reason() << std::endl;
        return;
    }

    glGenTextures(1, &m_RendererID);
    Bind();

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // 对齐

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB16F,
        width,
        height,
        0,
        GL_RGB,
        GL_FLOAT,
        data
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    stbi_image_free(data);
}

HDRTexture::~HDRTexture()
{
    glDeleteTextures(1, &m_RendererID);
}

void HDRTexture::Bind(unsigned int slot) const
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_RendererID);
}

unsigned int HDRTexture::GetID() const
{
    return m_RendererID;
}