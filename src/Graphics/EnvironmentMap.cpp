#include "EnvironmentMap.h"
#include <iostream>

// FOV，宽高比，近平面，远平面
const glm::mat4 EnvironmentMap::s_CaptureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);

// 获取6个方向的View，即前、后、左、右、上、下
const std::array<glm::mat4, 6> EnvironmentMap::s_CaptureViews = {
    glm::lookAt(glm::vec3(0), glm::vec3( 1, 0, 0), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3(-1, 0, 0), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 1, 0), glm::vec3(0, 0, 1)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0,-1, 0), glm::vec3(0, 0,-1)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 0, 1), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 0,-1), glm::vec3(0,-1, 0))
};

EnvironmentMap::~EnvironmentMap()
{
    if (m_EnvCubemap) 
    {
        glDeleteTextures(1, &m_EnvCubemap);
    }
    if (m_CaptureFBO) 
    {
        glDeleteFramebuffers(1, &m_CaptureFBO);
    }
    if (m_CaptureRBO) 
    {
        glDeleteRenderbuffers(1, &m_CaptureRBO);
    }
}

void EnvironmentMap::BuildFromEquirect(
    unsigned int equirectTextureID, 
    Shader& shader,
    const CubeMesh& cube, 
    int viewportWidth, 
    int viewportHeight)
{
    // 1. 创建 cubemap（6 面 RGB16F，线性，无 mipmap）
    glGenTextures(1, &m_EnvCubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_EnvCubemap);
    for (unsigned int i = 0; i < 6; ++i)
    {
        // 保存HDR颜色，用RGB16F
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, m_Size, m_Size, 0, GL_RGB, GL_FLOAT, nullptr);
    }

    // 设置三个方向的纹理边界模式
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 2. 捕获用 FBO + 深度 RBO
    glGenFramebuffers(1, &m_CaptureFBO);
    glGenRenderbuffers(1, &m_CaptureRBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_CaptureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, m_CaptureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, m_Size, m_Size);
    // 将 RBO 绑定到 FBO 的深度附件
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_CaptureRBO);

    // 3. 保存会被改的状态
    GLboolean cullWasOn = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_CULL_FACE);   // 相机在立方体内部，看到的是背面

    // 把输入的 HDR 全景图绑定到 Texture Unit 0
    shader.Bind();
    shader.SetInt("u_EquirectMap", 0);
    shader.SetMat4("u_Projection", s_CaptureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, equirectTextureID);

    // 将视口调整为 512 × 512， 只是在渲染 Cubemap 的某一个面并非渲染窗口
    glViewport(0, 0, m_Size, m_Size);
    for (unsigned int i = 0; i < 6; ++i)
    {
        shader.SetMat4("u_View", s_CaptureViews[i]);
        // 将 Cubemap 的第 i 个面作为当前 FBO 的颜色附件
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, m_EnvCubemap, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE){
            std::cout << "EnvCubemap FBO incomplete, face " << i << std::endl;
        }
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        cube.Draw();
    }

    // 4. 恢复状态
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, viewportWidth, viewportHeight);
    if (cullWasOn) {
        glEnable(GL_CULL_FACE);
    }
}

void EnvironmentMap::DrawSkyBox(Shader& shader, const CubeMesh& cube, const glm::mat4& view, const glm::mat4& projection) const
{
    glDepthFunc(GL_LEQUAL);                       // 天空盒深度恒为 1.0，要允许等于
    GLboolean cullWasOn = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_CULL_FACE);                      // 相机在立方体内部

    shader.Bind();
    shader.SetMat4("u_View", glm::mat4(glm::mat3(view)));   // 去掉平移，天空无视差
    shader.SetMat4("u_Projection", projection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_EnvCubemap);
    shader.SetInt("u_EnvMap", 0);
    cube.Draw();

    if (cullWasOn) {
        glEnable(GL_CULL_FACE);
    }
    glDepthFunc(GL_LESS);                         // 恢复
}