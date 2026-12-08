#include "TransparentPass.h"

TransparentPass::TransparentPass(Renderer& renderer)
    : m_Renderer(renderer)
{

}

TransparentPass::~TransparentPass()
{

}

void TransparentPass::Render(
    RenderQueue& queue,
    Camera& camera,
    const DrawContext& context
)
{

    queue.SortTransparent(camera);

    const std::vector<RenderItem>& renderTransparentItems =
        queue.GetTransparentItems();

    glColorMaski(1, GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);   // 屏蔽法线附件    

    for(const auto& item : renderTransparentItems)
    {
        m_Renderer.Draw(item, context);
    }

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);          // 恢复所有附件
}

void TransparentPass::Execute(FrameContext& frameContext)
{
    Render(*frameContext.queue, *frameContext.camera, *frameContext.drawContext);
}