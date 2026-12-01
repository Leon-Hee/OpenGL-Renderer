#include "GPUTimer.h"

GPUTimer::GPUTimer()
{
    glGenQueries(1, &m_Query);
}

GPUTimer::~GPUTimer()
{
    if (m_Query != 0)
    {
        glDeleteQueries(1, &m_Query);
    }
}

void GPUTimer::Begin()
{
    glBeginQuery(GL_TIME_ELAPSED, m_Query);
}

void GPUTimer::End()
{
    glEndQuery(GL_TIME_ELAPSED);
}

double GPUTimer::GetElapsedMilliseconds() const
{
    GLuint64 time = 0;

    glGetQueryObjectui64v(
        m_Query,
        GL_QUERY_RESULT,
        &time
    );

    return static_cast<double>(time) / 1000000.0;
}