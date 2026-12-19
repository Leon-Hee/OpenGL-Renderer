#include "MainPass.h"

MainPass::MainPass(Renderer& renderer)
    : m_Renderer(renderer)
{

}

MainPass::~MainPass()
{
}


void MainPass::Render(RenderQueue& queue, Camera& camera, const DrawContext& context)
{
    if(context.depthPrepassEbabled) {
        m_Renderer.SetDepthTestFunc(GL_EQUAL);
    } else {
        m_Renderer.SetDepthTestFunc(GL_LESS);
    }
    
    const std::vector<RenderItem>& renderOpaqueItems = queue.GetOpaqueItems();

    for(const auto& item : renderOpaqueItems) {
        
        m_Renderer.Draw(item, context);
    }
    m_Renderer.SetDepthTestFunc(GL_LESS);
}

void MainPass::Execute(FrameContext& frameContext) 
{
    Render(*frameContext.queue, *frameContext.camera, *frameContext.drawContext);
}