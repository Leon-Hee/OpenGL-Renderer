#include "EnvironmentMap.h"
#include <iostream>
#include <filesystem>
#include <algorithm>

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
    ReleaseTextures();
    if (m_BRDFLUT) {
        glDeleteTextures(1, &m_BRDFLUT);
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
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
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

    glBindTexture(GL_TEXTURE_CUBE_MAP, m_EnvCubemap);
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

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

void EnvironmentMap::BuildIrradiance(const CubeMesh& cubeMesh, unsigned int size)
{
    m_IrradianceShader = std::make_unique<Shader>(
        "../assets/shaders/equirect.vert",
        "../assets/shaders/irradiance_convolution.frag"
    );

    // CubeMap: 32*32 , RGB16F
    glGenTextures(1, &m_IrradianceMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_IrradianceMap);
    for(unsigned int i = 0; i < 6; i++) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, size, size, 0, GL_RGB, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // 临时FBO + 深度RBO（不能被shader采样） 32尺寸
    GLint prevFBO = 0;
    GLint prevViewPort[4]; // 保存之前的 Viewport 参数

    // 查询当前绑定的 Framebuffer ID，并保存到 prevFBO
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glGetIntegerv(GL_VIEWPORT, prevViewPort);
    GLboolean cullWasOn = glIsEnabled(GL_CULL_FACE);

    GLuint fbo, rbo;
    glGenFramebuffers(1, &fbo);
    glGenRenderbuffers(1, &rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    //GL_DEPTH_COMPONENT24	深度格式，24 位深度精度
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, size, size);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);

    m_IrradianceShader->Bind();
    m_IrradianceShader->SetInt("u_EnvMap", 0);
    m_IrradianceShader->SetMat4("u_Projection", s_CaptureProjection);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_EnvCubemap);

    // 设置当前渲染区域为 size × size
    glViewport(0, 0, size, size);
    // 开启背面剔除，可能导致需要渲染的立方体面被剔除
    glDisable(GL_CULL_FACE);

    for(unsigned int i = 0; i < 6; i++) {
        // 视角
        m_IrradianceShader->SetMat4("u_View", s_CaptureViews[i]);
        // 将一个 2D Texture 或 Cubemap 的某一个面，挂载到当前绑定的 Framebuffer 上，作为渲染目标
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, m_IrradianceMap, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        cubeMesh.Draw();
    }

    // 恢复状态并释放临时对象
    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
    glViewport(prevViewPort[0], prevViewPort[1], prevViewPort[2], prevViewPort[3]);
    if(cullWasOn) {
        glEnable(GL_CULL_FACE);
    }
    glDeleteFramebuffers(1, &fbo);
    glDeleteRenderbuffers(1, &rbo);
}

void EnvironmentMap::BindIrradiance(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_IrradianceMap);
}

void EnvironmentMap::BuildPrefilter(const CubeMesh& cubeMesh, unsigned int size, unsigned int maxMipLevels)
{
    m_PrefilterMaxMip = maxMipLevels;
    m_PrefilterShader = std::make_unique<Shader>(
        "../assets/shaders/equirect.vert",
        "../assets/shaders/prefilter.frag");   // 按你 Shader 构造函数的写法

    // 目标 cubemap：128x128，RGB16F，带 mipmap
    glGenTextures(1, &m_PrefilterMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_PrefilterMap);
    for (unsigned int i = 0; i < 6; ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, size, size, 0, GL_RGB, GL_FLOAT, nullptr);
    }
        
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // 必须先分配好 mip 内存，后面才能往各级里渲染
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

    // 保存状态，建临时 FBO
    GLint prevFBO = 0, prevViewPort[4];
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glGetIntegerv(GL_VIEWPORT, prevViewPort);
    GLboolean cullWasOn = glIsEnabled(GL_CULL_FACE);

    GLuint fbo, rbo;
    glGenFramebuffers(1, &fbo);
    glGenRenderbuffers(1, &rbo);

    // 着色器公共 uniform
    m_PrefilterShader->Bind();
    m_PrefilterShader->SetInt("u_EnvMap", 0);
    m_PrefilterShader->SetFloat("u_Resolution", (float)m_Size);   // 源 cubemap 的分辨率
    m_PrefilterShader->SetMat4("u_Projection", s_CaptureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_EnvCubemap);
    glDisable(GL_CULL_FACE);

    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // 逐级 mip：分辨率每级减半，粗糙度逐级增大
    for (unsigned int mip = 0; mip < maxMipLevels; mip++)
    {
        unsigned int mipSize = static_cast<unsigned int>(size * std::pow(0.5, mip));

        // 深度缓冲跟着 mip 尺寸重建
        glBindRenderbuffer(GL_RENDERBUFFER, rbo);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mipSize, mipSize);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);
        glViewport(0, 0, mipSize, mipSize);

        // 把 Mip Level 映射到 Roughness
        float roughness = (float)mip / (float)(maxMipLevels - 1);
        m_PrefilterShader->SetFloat("u_Roughness", roughness);

        for (unsigned int i = 0; i < 6; ++i)
        {
            m_PrefilterShader->SetMat4("u_View", s_CaptureViews[i]);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, m_PrefilterMap, mip);   // 最后一个参数是 mip 级
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            cubeMesh.Draw();
        }
    }

    // 恢复状态并释放临时对象
    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
    glViewport(prevViewPort[0], prevViewPort[1], prevViewPort[2], prevViewPort[3]);
    if (cullWasOn) glEnable(GL_CULL_FACE);
    glDeleteRenderbuffers(1, &rbo);
    glDeleteFramebuffers(1, &fbo);
}

void EnvironmentMap::BindPrefilter(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_PrefilterMap);
}


// 解决观察方向、表面粗糙度和 Fresnel 效应，应该如何影响镜面反射的能量
// 最终IBL光照公式：LoIBL = Ldiffuse + Lspecular
// Ldiffuse = kD * E(N) * albedo
// Lspecular = Lprefiltered(R, r) * (F0A + B)
// 符号	                含义
// E(N)	        生成的 Irradiance Map
// Lprefiltered	生成的 Prefilter Map
// R	        反射方向
// r	        Roughness
// F0	        正视角下的基础反射率
// A、B	        生成的 BRDF LUT
// A、B 只依赖：
// 1、N·V，法线观察方向夹角
// 2、Roughness，粗糙度
// BRDF LUT ：即提前计算所有可能组合，把结果存到一张二维纹理中
void EnvironmentMap::BuildBRDFLUT(unsigned int size)
{
    m_BRDFShader = std::make_unique<Shader>(
        "../assets/shaders/brdf.vert",
        "../assets/shaders/brdf.frag");   // 按你 Shader 构造函数的写法

    // 目标 2D 贴图：RG16F
    glGenTextures(1, &m_BRDFLUT);
    glBindTexture(GL_TEXTURE_2D, m_BRDFLUT);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16F, size, size, 0, GL_RG, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // 保存状态
    GLint prevFBO = 0, prevVP[4];
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glGetIntegerv(GL_VIEWPORT, prevVP);
    GLboolean cullWasOn  = glIsEnabled(GL_CULL_FACE);
    GLboolean depthWasOn = glIsEnabled(GL_DEPTH_TEST);

    // 临时 FBO，颜色附件就是 LUT
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D, m_BRDFLUT, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "BRDF LUT framebuffer not complete\n";

    glViewport(0, 0, size, size);
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT);

    // 画一个全屏三角形（core profile 必须绑一个 VAO，哪怕是空的）
    m_BRDFShader->Bind();
    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glDeleteVertexArrays(1, &vao);

    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
    glViewport(prevVP[0], prevVP[1], prevVP[2], prevVP[3]);
    if (cullWasOn) {
        glEnable(GL_CULL_FACE);
    }
    if (depthWasOn) {
        glEnable(GL_DEPTH_TEST);
    }
    glDeleteFramebuffers(1, &fbo);
}

void EnvironmentMap::BindBRDFLUT(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_BRDFLUT);
}

void EnvironmentMap::ReleaseTextures()
{
    if (m_EnvCubemap)    
    { 
        glDeleteTextures(1, &m_EnvCubemap);    
        m_EnvCubemap = 0; 
    }
    if (m_IrradianceMap) 
    { 
        glDeleteTextures(1, &m_IrradianceMap); 
        m_IrradianceMap = 0; 
    }
    if (m_PrefilterMap)  
    { 
        glDeleteTextures(1, &m_PrefilterMap);  
        m_PrefilterMap = 0; 
    }
    if (m_CaptureFBO)    
    { 
        glDeleteFramebuffers(1, &m_CaptureFBO);  
        m_CaptureFBO = 0; 
    }
    if (m_CaptureRBO)    
    { 
        glDeleteRenderbuffers(1, &m_CaptureRBO); 
        m_CaptureRBO = 0; 
    }
    // 不删 m_BRDFLUT：与环境无关，可复用
}


void EnvironmentMap::Init(const CubeMesh& cube, const std::string& hdrDir)
{
    m_Cube = &cube;
    m_HDRDir = hdrDir;
    m_EquirectShader = std::make_unique<Shader>(
        "../assets/shaders/equirect.vert", "../assets/shaders/equirect.frag");
    BuildBRDFLUT();          // 与环境无关，只算一次
    Rescan();
    if (!m_Files.empty()) RequestLoad(m_Files[0]);
}

void EnvironmentMap::Rescan()
{
    m_Files.clear();
    std::error_code ec;      // 目录不存在时不抛异常
    for (auto& e : std::filesystem::directory_iterator(m_HDRDir, ec))
        if (e.path().extension() == ".hdr") m_Files.push_back(e.path().string());
    std::sort(m_Files.begin(), m_Files.end());
}

void EnvironmentMap::RequestLoad(const std::string& path) { m_Pending = path; }

bool EnvironmentMap::ApplyPending(int fbW, int fbH)
{
    if (m_Pending.empty()) return false;
    std::string path = std::move(m_Pending);
    m_Pending.clear();

    // 先读后换：读失败时旧环境原样保留
    auto hdr = std::make_unique<HDRTexture>(path);
    if (hdr->GetID() == 0) return false;

    ReleaseTextures();
    BuildFromEquirect(hdr->GetID(), *m_EquirectShader, *m_Cube, fbW, fbH);
    BuildIrradiance(*m_Cube, 32);
    BuildPrefilter(*m_Cube, 256, 8);
    m_Source = std::move(hdr);   // 旧 HDR 在这里析构，不泄漏

    auto it = std::find(m_Files.begin(), m_Files.end(), path);
    m_Current = (it == m_Files.end()) ? -1 : int(it - m_Files.begin());
    return true;
}
