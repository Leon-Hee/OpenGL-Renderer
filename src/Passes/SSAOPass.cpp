#include "SSAOPass.h"
#include <random>

SSAOPass::SSAOPass(
    ScreenQuad& screenquad,
    Shader& shader,
    Renderer& renderer,
    int width,
    int height,
    Shader& blurShader
)
    :
    m_ScreenQuad(screenquad),
    m_Shader(shader),
    m_Renderer(renderer),
    m_Framebuffer(width, height, false, true),
    m_NoiseTexture(0),
    m_BlurShader(blurShader),
    m_AOFramebuffer(width / 2, height / 2, false, false) // 优化，采用半分辨率ao
{
    GenerateKernel();
    GenerateNoiseTexture();
}

SSAOPass::~SSAOPass()
{
}


void SSAOPass::Render(
    unsigned int colorTexture,
    unsigned int depthTexture,
    unsigned int normalTexture,
    const glm::mat4& projection,
    const glm::mat4& view,
    int width,
    int height
)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_AOFramebuffer.GetFramebuffer());

    m_Renderer.SetViewPort(
        0,
        0,
        width / 2,
        height / 2
    );

    m_Renderer.SetDepthTest(false);
    m_Renderer.SetDepthWrite(false);

    m_Shader.Bind();

    m_Shader.SetInt("colorTexture", 0);
    m_Shader.SetInt("depthTexture", 1);
    m_Shader.SetInt("normalTexture", 2);
    m_Shader.SetInt("noiseTexture", 3);

    m_Shader.SetMat4("projection", projection);
    m_Shader.SetMat4("inverseProjection", glm::inverse(projection));
    m_Shader.SetMat4("u_View", view);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(
        GL_TEXTURE_2D,
        colorTexture
    );

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(
        GL_TEXTURE_2D,
        depthTexture
    );

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(
        GL_TEXTURE_2D,
        normalTexture
    );

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(
        GL_TEXTURE_2D,
        m_NoiseTexture
    );

    m_ScreenQuad.Draw();

    glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer.GetFramebuffer());
    m_Renderer.SetViewPort(0, 0, width, height);

    m_BlurShader.Bind();
    m_BlurShader.SetInt("colorTexture", 0);
    m_BlurShader.SetInt("aoTexture", 1);
    m_BlurShader.SetInt("depthTexture", 2); // 绑深度图，防止天空参与ao计算

    

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorTexture);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_AOFramebuffer.GetColorAttachment());
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, depthTexture);

    m_ScreenQuad.Draw();

    glActiveTexture(GL_TEXTURE0);  

    m_Framebuffer.Unbind();
}

unsigned int SSAOPass::GetOutputTexture()
{
    return m_Framebuffer.GetColorAttachment();
}

void SSAOPass::GenerateKernel() // 随机半球方向 → 归一化 → 非线性缩放（近处密、远处疏）→ 保存为 SSAO 采样偏移向量数组
{
    std::mt19937 rng(42); // 随机数种子
    std::uniform_real_distribution<float> randomFloat(0.0f, 1.0f); // 可以生成0.0f到1.0f之间的随机数，等概率

    m_SampleKernel.clear();
    m_SampleKernel.reserve(32); // 提前分配内存

    
    for(int i = 0; i < 32; i++) {
        glm::vec3 sample(
            randomFloat(rng) * 2.0f - 1.0f,
            randomFloat(rng) * 2.0f - 1.0f,
            randomFloat(rng)
        );

        sample = glm::normalize(sample);

        float scale = static_cast<float>(i) / 31.0f; // 让采样点集中在片元附近
        scale = 0.1f + scale * scale * 0.9f; // 让采样点集中在片元附近

        sample *= scale; // 得到采样偏移

        m_SampleKernel.push_back(sample);
    }
        

    // 优化，使用一次调用，一次性传入32个元素而不是32次调用，明显快了2倍
    m_Shader.Bind();
    m_Shader.SetVec3Array(
        "samples",
        m_SampleKernel.data(),
        static_cast<int>(m_SampleKernel.size())
    );
}


void SSAOPass::GenerateNoiseTexture() // 生成16个方向使得采样多样化
{
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> randomFloat(-1.0f, 1.0f);

    std::vector<glm::vec3> noiseData;

    for(int i = 0; i < 16; i++) {
        noiseData.emplace_back(
            randomFloat(rng),
            randomFloat(rng),
            0.0f
        );
    }

    glGenTextures(1, &m_NoiseTexture);
    glBindTexture(GL_TEXTURE_2D, m_NoiseTexture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB16F,
        4,
        4,
        0,
        GL_RGB,
        GL_FLOAT,
        noiseData.data()
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_NEAREST
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_NEAREST
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT
    );

    glBindTexture(GL_TEXTURE_2D, 0);
}

unsigned int SSAOPass::GetOutputFramebuffer() const
{
    return m_Framebuffer.GetFramebuffer();
}

void SSAOPass::OnResize(int width, int height)
{
    m_Framebuffer.Resize(width, height);
    m_AOFramebuffer.Resize(width / 2, height / 2);
}

void SSAOPass::Execute(FrameContext& frameContext)
{
    Framebuffer& scene = *frameContext.SceneFramebuffer;

    Render(
        scene.GetColorAttachment(), 
        scene.GetDepthAttachment(), 
        scene.GetNormalAttachment(), 
        frameContext.camera->GetProjectionMatrix(), 
        frameContext.camera->GetViewMatrix(),
        scene.GetWidth(), 
        scene.GetHeight()
    );

    frameContext.currentTexture = GetOutputTexture();
    frameContext.currentFramebuffer = GetOutputFramebuffer();
}