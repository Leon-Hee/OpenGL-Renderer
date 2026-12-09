#pragma once
#include "../Renderer/RenderQueue.h"
#include "../Core/Camera.h"
#include "../Renderer/DrawContext.h"
#include "../Graphics/Framebuffer.h"
#include "FrameContext.h"
#include "../Debug/GPUTimer.h"
#include "../Core/GLInclude.h"

class RenderPass
{
private:
    bool m_Enabled = true;
    GPUTimer m_Timer;
    double m_GPUTime = 0.0;
public:
    virtual ~RenderPass() = default;
    virtual void Execute(FrameContext& frameContext) = 0;
    virtual void OnResize(int width, int height) {};
    virtual bool IsPostEffect() const {return false;}

    void Run(FrameContext& frameContext) {
        if(!m_Enabled) {
            m_GPUTime = 0.0;
            return;
        }
        m_Timer.Begin();
        Execute(frameContext);
        m_Timer.End();
        m_GPUTime = m_Timer.GetElapsedMilliseconds();
    }

    void SetPassEnabled(bool enabled) {
        m_Enabled = enabled;
    }

    bool IsEnabled() const {
        return m_Enabled;
    }   
    double GetTime() const {
        return m_GPUTime;
    }
    void ResetTime() {
        m_GPUTime = 0.0;
    }
};


