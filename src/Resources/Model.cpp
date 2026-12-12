
#define TINYOBJLOADER_IMPLEMENTATION
#include "../tinyobjloader.h"

#include "Model.h"

#include <filesystem>
#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

#include <glm/glm.hpp>

Model::Model(
    const std::string& path,
    Shader& shader,
    Texture& white,
    Texture& flatNormal)
{
    namespace fs = std::filesystem;

    m_Name = fs::path(path).stem().string();
    std::string dir = fs::path(path).parent_path().string();

    tinyobj::ObjReaderConfig cfg;
    cfg.triangulate = true;
    cfg.mtl_search_path = dir;

    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(path, cfg))
    {
        std::cerr << "OBJ load failed: "
                  << reader.Error() << "\n";
        return;
    }

    const auto& attr = reader.GetAttrib();

    // =====================================================
    // 1. 包围盒 -> 居中并缩放到最大边长 1
    // =====================================================

    glm::vec3 mn(1e9f);
    glm::vec3 mx(-1e9f);

    for (size_t i = 0; i + 2 < attr.vertices.size(); i += 3)
    {
        glm::vec3 p(
            attr.vertices[i],
            attr.vertices[i + 1],
            attr.vertices[i + 2]
        );

        mn = glm::min(mn, p);
        mx = glm::max(mx, p);
    }

    glm::vec3 center = (mn + mx) * 0.5f;
    glm::vec3 ext = mx - mn;

    float maxExt = std::max({ ext.x, ext.y, ext.z });
    float scale = maxExt > 1e-6f ? 1.0f / maxExt : 1.0f;


    // =====================================================
    // 2. 材质与纹理初始化
    // =====================================================

    const auto& mats = reader.GetMaterials();
    int matCount = (int)mats.size();

    // 每个材质对应一张 diffuse texture
    // 最后一个槽位用于没有有效材质的面
    std::vector<Texture*> texOf(matCount + 1, &white);

    for (int i = 0; i < matCount; ++i)
    {
        if (!mats[i].diffuse_texname.empty())
        {
            auto tex = std::make_unique<Texture>(
                (fs::path(dir) / mats[i].diffuse_texname).string(),
                true
            );

            texOf[i] = tex.get();

            m_Textures.push_back(std::move(tex));
        }
    }

    // 每个 OBJ 材质创建一个 Material
    // 额外创建一个默认材质
    for (int i = 0; i <= matCount; ++i)
    {
        auto material = std::make_unique<Material>(
            shader,
            *texOf[i],
            flatNormal
        );

        material->SetRenderType(RenderType::Opaque);

        m_Materials.push_back(std::move(material));
    }


    // =====================================================
    // 3. 顶点布局
    // =====================================================

    VertexBufferLayout layout;

    layout.PushFloat(3); // Position
    layout.PushFloat(2); // UV
    layout.PushFloat(3); // Normal
    layout.PushFloat(3); // Tangent


    // =====================================================
    // 4. 按材质 ID 对三角形分桶
    // =====================================================

    std::vector<std::vector<float>> vb(matCount + 1);

    for (const auto& shape : reader.GetShapes())
    {
        const auto& ind = shape.mesh.indices;

        for (size_t f = 0; f + 2 < ind.size(); f += 3)
        {
            // 获取当前三角形的材质 ID
            int matId = -1;

            if (f / 3 < shape.mesh.material_ids.size())
                matId = shape.mesh.material_ids[f / 3];

            if (matId < 0 || matId >= matCount)
                matId = matCount;

            // 当前三角形所属材质的顶点桶
            auto& v = vb[matId];


            // -------------------------------------------------
            // 读取三角形三个顶点
            // -------------------------------------------------

            glm::vec3 p[3], n[3];
            glm::vec2 uv[3];

            bool hasN = true;

            for (int k = 0; k < 3; ++k)
            {
                const auto& i = ind[f + k];

                // Position
                p[k] = (
                    glm::vec3(
                        attr.vertices[3 * i.vertex_index],
                        attr.vertices[3 * i.vertex_index + 1],
                        attr.vertices[3 * i.vertex_index + 2]
                    ) - center
                ) * scale;


                // UV
                uv[k] = i.texcoord_index >= 0
                    ? glm::vec2(
                        attr.texcoords[2 * i.texcoord_index],
                        attr.texcoords[2 * i.texcoord_index + 1]
                    )
                    : glm::vec2(0.0f);


                // Normal
                if (i.normal_index >= 0)
                {
                    n[k] = glm::vec3(
                        attr.normals[3 * i.normal_index],
                        attr.normals[3 * i.normal_index + 1],
                        attr.normals[3 * i.normal_index + 2]
                    );
                }
                else
                {
                    hasN = false;
                }
            }


            // -------------------------------------------------
            // 缺失法线时使用面法线
            // -------------------------------------------------

            glm::vec3 e1 = p[1] - p[0];
            glm::vec3 e2 = p[2] - p[0];

            glm::vec3 fn = glm::cross(e1, e2);

            fn = glm::length(fn) > 1e-12f
                ? glm::normalize(fn)
                : glm::vec3(0, 1, 0);

            if (!hasN)
                n[0] = n[1] = n[2] = fn;


            // -------------------------------------------------
            // 计算 Tangent
            // -------------------------------------------------

            glm::vec2 d1 = uv[1] - uv[0];
            glm::vec2 d2 = uv[2] - uv[0];

            float det = d1.x * d2.y - d2.x * d1.y;

            glm::vec3 t(1, 0, 0);

            if (std::abs(det) > 1e-8f)
            {
                glm::vec3 tt =
                    (e1 * d2.y - e2 * d1.y) / det;

                if (glm::length(tt) > 1e-8f)
                    t = glm::normalize(tt);
            }


            // -------------------------------------------------
            // 写入当前材质的顶点桶
            // Position(3) + UV(2) + Normal(3) + Tangent(3)
            // -------------------------------------------------

            for (int k = 0; k < 3; ++k)
            {
                v.insert(v.end(), {
                    p[k].x, p[k].y, p[k].z,
                    uv[k].x, uv[k].y,
                    n[k].x, n[k].y, n[k].z,
                    t.x, t.y, t.z
                });
            }
        }
    }


    // =====================================================
    // 5. 每个非空材质桶创建一个 Mesh
    // =====================================================

    for (int i = 0; i <= matCount; ++i)
    {
        if (vb[i].empty())
            continue;

        // 每个顶点包含 11 个 float
        unsigned int n = (unsigned int)(vb[i].size() / 11);

        // 顶点按顺序排列，索引为 0, 1, 2...
        std::vector<unsigned int> idx(n);

        for (unsigned int k = 0; k < n; ++k)
            idx[k] = k;

        m_Meshes.push_back(
            std::make_unique<Mesh>(
                vb[i].data(),
                vb[i].size() * sizeof(float),
                *m_Materials[i],
                layout,
                idx.data(),
                idx.size() * sizeof(unsigned int)
            )
        );
    }


    // =====================================================
    // 6. 加载结果
    // =====================================================

    std::cout
        << "[Model] " << m_Name
        << " shapes=" << reader.GetShapes().size()
        << " materials=" << matCount
        << " meshes=" << m_Meshes.size()
        << " textures=" << m_Textures.size()
        << "\n";
}
