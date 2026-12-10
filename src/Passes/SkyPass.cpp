#include "SkyPass.h"
#include "FrameContext.h"

void SkyPass::Execute(FrameContext& frameContext)
{
    m_EnvMap->DrawSkyBox(*m_Shader, *m_Cube, frameContext.drawContext->view, frameContext.drawContext->projection);
}