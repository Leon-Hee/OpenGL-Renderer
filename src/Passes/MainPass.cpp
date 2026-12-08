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
    const std::vector<RenderItem>& renderOpaqueItems = queue.GetOpaqueItems();

    for(const auto& item : renderOpaqueItems) {
        
        m_Renderer.Draw(item, context);
    }
    
}

void MainPass::Execute(FrameContext& frameContext) 
{
    Render(*frameContext.queue, *frameContext.camera, *frameContext.drawContext);
}