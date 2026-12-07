#include "GPUTimer.h"

GPUTimer::GPUTimer()
{
    glGenQueries(2, m_Query);
}

GPUTimer::~GPUTimer()
{
    glDeleteQueries(2, m_Query);
}

void GPUTimer::Begin()
{
    glBeginQuery(GL_TIME_ELAPSED, m_Query[m_Index]);
}

void GPUTimer::End()
{
    glEndQuery(GL_TIME_ELAPSED);
    m_Pending[m_Index] = true;

    
    int previous = 1 - m_Index;
    if (m_Pending[previous])
    {
        GLuint available = 0;
        glGetQueryObjectuiv(m_Query[previous], GL_QUERY_RESULT_AVAILABLE, &available);

        if (available)
        {
            GLuint64 time = 0;
            glGetQueryObjectui64v(m_Query[previous], GL_QUERY_RESULT, &time);
            m_LastMilliseconds = static_cast<double>(time) / 1000000.0;
            m_Pending[previous] = false;
        }
    }

    m_Index = previous;
}

double GPUTimer::GetElapsedMilliseconds() const
{
    return m_LastMilliseconds;
}