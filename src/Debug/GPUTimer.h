#pragma once

#include "../Core/GLInclude.h"

class GPUTimer
{
public:
    GPUTimer();
    ~GPUTimer();

    void Begin();
    void End();

    double GetElapsedMilliseconds() const;

private:
    GLuint m_Query[2] = { 0, 0 };
    bool m_Pending[2] = { false, false };
    int m_Index = 0;
    double m_LastMilliseconds = 0.0;
};