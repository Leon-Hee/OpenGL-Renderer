#include "RenderBatch.h"

RenderBatch::RenderBatch(const std::string& name, RenderBatchType& type) : m_Name(name), m_RenderBatchType(type)
{
}

void RenderBatch::AddPass(RenderPass& pass) 
{
    m_Passes.push_back(&pass);
}

const std::string& RenderBatch::GetName() const
{
    return m_Name;
}

const std::vector<RenderPass*>& RenderBatch::GetPasses() const
{
    return m_Passes;
}

size_t RenderBatch::GetPassCount() const
{
    return m_Passes.size();
}

const RenderBatchType RenderBatch::GetType() const
{
    return m_RenderBatchType;
}
