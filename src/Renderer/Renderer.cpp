#include "Renderer.h"
#include <GLFW/glfw3.h>

void Renderer::BeginFrame() 
{
    SetDepthTest(true);
    SetDepthWrite(true);
    SetBlend(false);
    SetFaceCulling(true);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
}

void Renderer::Clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // 清空颜色和深度缓冲区
}

void Renderer::EndFrame()
{

}

void Renderer::Init()
{
    SetDepthTest(true);
    SetDepthTestFunc(GL_LESS);
    SetDepthWrite(true);
    SetBlend(false);
    SetWireFrame(false);
    SetFaceCulling(true);
    SetFrontFace(GL_CCW);
    SetCullFace(GL_BACK);
    
}

void Renderer::Draw(const RenderItem& renderItem, const DrawContext& context)
{
    Material& material = renderItem.m_Mesh->GetMaterial();
    material.Bind();
    SetRenderType(material.GetRenderType());

    material.SetFloat("u_Time", (float)glfwGetTime());

    material.SetMat4("u_Model", renderItem.m_Transform->GetMatrix());
    material.SetMat4("u_View", context.view);
    material.SetMat4("u_Projection", context.projection);
    material.SetMat4("u_LightSpaceMatrix", context.lightSpaceMatrix);
    material.SetVec3("u_CameraPosition", glm::vec3(glm::inverse(context.view)[3]));
    material.SetFloat("u_AmbientStrength", m_AmbientStrength);
    material.SetFloat("u_Metallic", material.m_Metallic);
    material.SetFloat("u_Roughness", material.m_Roughness);
    material.SetInt("u_HasORMMap", material.HasORMTexture() ? 1 : 0);
    m_EnvMap->BindIrradiance(5);
    material.SetInt("u_IrradianceMap", 5);
    m_EnvMap->BindPrefilter(6);
    material.SetInt("u_PrefilterMap", 6);
    material.SetFloat("u_PrefilterMaxMip", (float)(m_EnvMap->GetPrefilterMaxMip() - 1));
    m_EnvMap->BindBRDFLUT(7);
    material.SetInt("u_BRDFLUT", 7);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(
        GL_TEXTURE_2D,
        context.shadowMap
    );
    material.SetInt(
        "u_ShadowMap",
        2
    );

    if (material.HasORMTexture())
    {
        material.GetORMTexture()->Bind_2D(4);

        material.SetInt("u_ORMMap", 4);
    }


    material.SetInt(
        "u_ShadowEnabled",
        context.shadowEnabled ? 1 : 0
    );
    UploadLights(material.GetShader(), *context.lights);
    renderItem.m_Mesh->Draw();
}

void Renderer::SetClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}

void Renderer::SetViewPort(int x, int y, int width, int height)
{
    glViewport(x, y, width, height);
}

void Renderer::SetWireFrame(bool enabled)
{
    if(enabled)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
}

void Renderer::SetDepthTest(bool enabled)
{
    if(enabled)
    {
        glEnable(GL_DEPTH_TEST);
    }
    else 
    {
        glDisable(GL_DEPTH_TEST);
    }
}

void Renderer::SetBlend(bool enabled)
{
    if(enabled)
    {
        glEnable(GL_BLEND);
    }
    else
    {
        glDisable(GL_BLEND);
    }
}

void Renderer::SetBlendFunc(unsigned int source, unsigned int destination)
{
    glBlendFunc(
        source,
        destination
    );
}

void Renderer::SetDepthWrite(bool enabled)
{
    if(enabled)
    {
        glDepthMask(GL_TRUE);
    }
    else
    {
        glDepthMask(GL_FALSE);
    }
}

void Renderer::SetRenderType(RenderType type)
{
    if(type == RenderType::Opaque)
    {
        SetDepthTest(true);
        SetDepthWrite(true);
        SetBlend(false);
    }
    else if(type == RenderType::Transparent)
    {
        SetDepthTest(true);
        SetDepthWrite(false);
        SetBlend(true);
        SetBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
}



void Renderer::SetDepthTestFunc(unsigned int function)
{
    glDepthFunc(function);
}

void Renderer::SetFaceCulling(bool enabled)
{
    if(enabled)
    {
        glEnable(GL_CULL_FACE);
    }
    else
    {
        glDisable(GL_CULL_FACE);
    }
}

void Renderer::SetFrontFace(unsigned int mode)
{
    glFrontFace(mode);
}

void Renderer::SetCullFace(unsigned int mode)
{
    glCullFace(mode);
}

void Renderer::ClearDepth()
{
    glClear(GL_DEPTH_BUFFER_BIT);
}

void Renderer::SetEnvironmentMap(EnvironmentMap* envMap)
{
    m_EnvMap = envMap;
}

void Renderer::UploadLights(Shader& s, const std::vector<Light>& lights)
{
    int n = std::min((int)lights.size(), 8);
    s.SetInt("u_LightCount", n);
    for (int i = 0; i < n; ++i)
    {
        const Light& l = lights[i];
        std::string p = "u_Lights[" + std::to_string(i) + "].";
        s.SetInt  (p + "type",        (int)l.GetType());
        s.SetVec3 (p + "position",    l.GetPosition());
        s.SetVec3 (p + "direction",   glm::normalize(l.GetDirection()));
        s.SetVec3 (p + "color",       l.GetColor());
        s.SetFloat(p + "intensity",   l.GetIntensity());
        s.SetFloat(p + "constant",    l.GetConstant());
        s.SetFloat(p + "linear",      l.GetLinear());
        s.SetFloat(p + "quadratic",   l.GetQuadratic());
        s.SetFloat(p + "innerCutoff", l.GetInnerCutoff());
        s.SetFloat(p + "outerCutoff", l.GetOuterCutoff());
    }
}