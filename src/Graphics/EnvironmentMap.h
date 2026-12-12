#pragma once
#include "../Core/GLInclude.h"
#include "../Resources/CubeMesh.h"
#include "../Resources/Shader.h"
#include <array>

class EnvironmentMap
{
private:
    unsigned int m_EnvCubemap = 0; // 最终生成的环境 Cubemap
    unsigned int m_CaptureFBO = 0; // 用于把渲染结果写入 Cubemap
    unsigned int m_CaptureRBO = 0; // 提供深度缓冲
    int m_Size = 512; // Cubemap 每个面的分辨率

    static const glm::mat4 s_CaptureProjection;
    static const std::array<glm::mat4, 6> s_CaptureViews;

    unsigned int m_IrradianceMap = 0;
    std::unique_ptr<Shader> m_IrradianceShader;

    unsigned int m_PrefilterMap = 0; // 存储最终生成的 Specular Prefilter Cubemap 的 OpenGL Texture ID
    unsigned int m_PrefilterMaxMip = 5; // 记录预过滤贴图的 mip 层级数量
    std::unique_ptr<Shader> m_PrefilterShader; // 执行 GGX Importance Sampling 的 Shader

    unsigned int m_BRDFLUT = 0;
    std::unique_ptr<Shader> m_BRDFShader;

public:
    EnvironmentMap() = default;
    ~EnvironmentMap();
    EnvironmentMap(const EnvironmentMap&) = delete; // 禁止拷贝构造
    EnvironmentMap& operator=(const EnvironmentMap&) = delete; // 禁止拷贝赋值

    // equirectTextureID: HDRTexture 的 GL id；viewportWidth/Height: 帧缓冲像素尺寸，用于恢复视口
    void BuildFromEquirect(unsigned int equirectTextureID, Shader& equirectShader, const CubeMesh& cube, int viewportWidth, int viewportHeight);
    unsigned int GetCubemap() const { return m_EnvCubemap; }

    void DrawSkyBox(Shader& shader, const CubeMesh& cube, const glm::mat4& view, const glm::mat4& projection) const;

    void BuildIrradiance(const CubeMesh& cubeMesh, unsigned int size = 32);
    void BindIrradiance(unsigned int unit) const;

    void BuildPrefilter(const CubeMesh& cubeMesh, unsigned int size = 128, unsigned int maxMipLevels = 5);
    void BindPrefilter(unsigned int unit) const;
    unsigned int GetPrefilterMaxMip() const {return m_PrefilterMaxMip;}

    void BuildBRDFLUT(unsigned int size = 512);
    void BindBRDFLUT(unsigned int unit) const;

};