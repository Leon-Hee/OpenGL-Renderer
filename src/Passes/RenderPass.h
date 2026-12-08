#pragma once
#include "../Renderer/RenderQueue.h"
#include "../Core/Camera.h"
#include "glm/glm.hpp"
#include "../Renderer/DrawContext.h"
#include "../Graphics/Framebuffer.h"
#include "FrameContext.h"

class RenderPass
{
private:
    
public:
    virtual ~RenderPass() = default;
    virtual void Execute(FrameContext& frameContext){};
};


