#pragma once 
#include "../Core/GLInclude.h"
#include <string>
#include <iostream>


class HDRTexture
{
private:
    unsigned int m_RendererID = 0;
public:
    HDRTexture(const HDRTexture&) = delete;
    HDRTexture& operator=(const HDRTexture&) = delete;
    HDRTexture(const std::string& path);
    ~HDRTexture();

    void Bind(unsigned int slot = 0) const;
    unsigned int GetID() const;
};

