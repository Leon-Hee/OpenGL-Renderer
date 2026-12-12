#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Mesh.h"
#include "Material.h"
#include "Texture.h"
#include "Shader.h"
#include "../Renderer/RenderQueue.h"
#include "../Scene/Transform.h"
#include <iostream>

class Model {
public:
    Model(const std::string& objPath, Shader& shader, Texture& white, Texture& flatNormal);

    void SetShader(Shader& s) { 
        for (auto& m : m_Materials) m->SetShader(s); 
    }
    void Submit(RenderQueue& q, Transform& t) const {
        for (auto& m : m_Meshes) q.Submit(*m, t);
    }
    const std::string& GetName() const 
    { 
        return m_Name; 
    }
    bool IsValid() const 
    { 
        return !m_Meshes.empty(); 
    }

private:
    std::string m_Name;

    std::vector<std::unique_ptr<Texture>>  m_Textures;   // 每个材质一张，空的用兜底
    std::vector<std::unique_ptr<Material>> m_Materials;
    std::vector<std::unique_ptr<Mesh>>     m_Meshes;
    Shader* m_CurrentShader = nullptr;
};