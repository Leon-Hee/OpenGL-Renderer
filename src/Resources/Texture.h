#pragma once
#include "../Core/GLInclude.h"
#include <string>


class Texture
{
private:
    unsigned int m_RendererID = 0;
    
public:
    Texture(const std::string& path, bool srgb = false); // srgb已经存了经过一次gamma的数据，在此对srgb进行解码，防止两次gamma
    ~Texture();

    void Bind_2D(unsigned int slot = 0) const;
    void Unbind_2D() const;
    unsigned int GetID() const;
};


