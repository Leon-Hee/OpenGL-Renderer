#pragma once 

#include "../Passes/RenderPass.h"
#include "vector"
#include "string"
#include "RenderBatchType.h"

class RenderBatch
{
private:
    const std::string m_Name;
    std::vector<RenderPass*> m_Passes;
    RenderBatchType m_RenderBatchType;
public:
    RenderBatch(const std::string& name, RenderBatchType& type);
    void AddPass(RenderPass& pass);
    const std::string& GetName() const;
    const RenderBatchType GetType() const;
    const std::vector<RenderPass*>& GetPasses() const;
    size_t GetPassCount() const;
   
};


