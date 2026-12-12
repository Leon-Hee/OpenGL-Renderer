#define TINYOBJLOADER_IMPLEMENTATION
#include "../tinyobjloader.h"
#include "Model.h"
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <glm/glm.hpp>

Model::Model(const std::string& path, Shader& shader, Texture& white, Texture& flatNormal)
{
    namespace fs = std::filesystem;
    m_Name = fs::path(path).stem().string();
    std::string dir = fs::path(path).parent_path().string();

    tinyobj::ObjReaderConfig cfg;
    cfg.triangulate = true;
    cfg.mtl_search_path = dir;
    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(path, cfg)) {
        std::cerr << "OBJ load failed: " << reader.Error() << "\n";
        return;
    }
    const auto& attr = reader.GetAttrib();

    // 1) 包围盒 -> 居中并缩放到最大边长 1
    glm::vec3 mn(1e9f), mx(-1e9f);
    for (size_t i = 0; i + 2 < attr.vertices.size(); i += 3) {
        glm::vec3 p(attr.vertices[i], attr.vertices[i+1], attr.vertices[i+2]);
        mn = glm::min(mn, p);
        mx = glm::max(mx, p);
    }
    glm::vec3 center = (mn + mx) * 0.5f;
    glm::vec3 ext = mx - mn;
    float maxExt = std::max({ext.x, ext.y, ext.z});
    float scale = maxExt > 1e-6f ? 1.0f / maxExt : 1.0f;

    // 2) 漫反射贴图：取第一张，没有就用白色
    Texture* diffuse = &white;
    for (const auto& m : reader.GetMaterials()) {
        if (!m.diffuse_texname.empty()) {
            m_Diffuse = std::make_unique<Texture>((fs::path(dir) / m.diffuse_texname).string(), true);
            diffuse = m_Diffuse.get();
            break;
        }
    }
    m_Material = std::make_unique<Material>(shader, *diffuse, flatNormal);
    m_Material->SetRenderType(RenderType::Opaque);

    VertexBufferLayout layout;           // 位置3 UV2 法线3 切线3
    layout.PushFloat(3); layout.PushFloat(2); layout.PushFloat(3); layout.PushFloat(3);

        // 3) 所有 shape 合并成一个 Mesh
    std::vector<float> v;
    std::vector<unsigned int> idx;

    for (const auto& shape : reader.GetShapes())
    {
        const auto& ind = shape.mesh.indices;

        for (size_t f = 0; f + 2 < ind.size(); f += 3)
        {
            glm::vec3 p[3], n[3];
            glm::vec2 uv[3];
            bool hasN = true;
            for (int k = 0; k < 3; ++k) {
                const auto& i = ind[f + k];
                p[k] = (glm::vec3(attr.vertices[3*i.vertex_index],
                                  attr.vertices[3*i.vertex_index+1],
                                  attr.vertices[3*i.vertex_index+2]) - center) * scale;
                uv[k] = i.texcoord_index >= 0
                    ? glm::vec2(attr.texcoords[2*i.texcoord_index],
                                attr.texcoords[2*i.texcoord_index+1])
                    : glm::vec2(0.0f);
                if (i.normal_index >= 0)
                    n[k] = glm::vec3(attr.normals[3*i.normal_index],
                                     attr.normals[3*i.normal_index+1],
                                     attr.normals[3*i.normal_index+2]);
                else
                    hasN = false;
            }

            glm::vec3 e1 = p[1] - p[0], e2 = p[2] - p[0];
            glm::vec3 fn = glm::cross(e1, e2);
            fn = glm::length(fn) > 1e-12f ? glm::normalize(fn) : glm::vec3(0, 1, 0);
            if (!hasN) n[0] = n[1] = n[2] = fn;

            glm::vec2 d1 = uv[1] - uv[0], d2 = uv[2] - uv[0];
            float det = d1.x * d2.y - d2.x * d1.y;
            glm::vec3 t(1, 0, 0);
            if (std::abs(det) > 1e-8f) {
                glm::vec3 tt = (e1 * d2.y - e2 * d1.y) / det;
                if (glm::length(tt) > 1e-8f) t = glm::normalize(tt);
            }

            for (int k = 0; k < 3; ++k) {
                v.insert(v.end(), {p[k].x, p[k].y, p[k].z,
                                   uv[k].x, uv[k].y,
                                   n[k].x, n[k].y, n[k].z,
                                   t.x, t.y, t.z});
                idx.push_back((unsigned int)idx.size());
            }
        }
    }

    if (!idx.empty())
        m_Meshes.push_back(std::make_unique<Mesh>(
            v.data(), v.size() * sizeof(float), *m_Material, layout,
            idx.data(), idx.size() * sizeof(unsigned int)));

    std::cout << "[Model] " << m_Name << " shapes=" << reader.GetShapes().size()
          << " meshes=" << m_Meshes.size() << "\n";
}