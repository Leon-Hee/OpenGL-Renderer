#pragma once
#include "../Core/GLInclude.h"


class ScreenQuad
{
private:
    unsigned int m_VAO;
    unsigned int m_VBO;
public:
    ScreenQuad(/* args */);
    ~ScreenQuad();

    void Draw();
};


