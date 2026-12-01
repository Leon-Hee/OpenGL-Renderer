#pragma once

#include <OpenGL/gl3.h>

class GPUTimer
{
public:
    GPUTimer();
    ~GPUTimer();

    void Begin();
    void End();

    double GetElapsedMilliseconds() const;

private:
    GLuint m_Query = 0;
};