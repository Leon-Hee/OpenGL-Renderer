#pragma once
#include <vector>
#include <string>
#include <memory>
#include <filesystem>
#include <system_error>
#include <algorithm>
#include "../Resources/Model.h"
#include "../Resources/ShaderLibrary.h"
#include "../Resources/Texture.h"
#include "Transform.h"
#include "Light.h"  

struct SceneObject {
    std::string name;
    std::unique_ptr<Model> model;
    glm::vec3 pos{0.0f}, rot{0.0f};
    float scale = 1.0f;
    int shaderIndex = 0;
    Transform transform{glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)};
};

struct SceneState {
    std::vector<std::unique_ptr<SceneObject>> objects;
    std::vector<Light> lights;
    ShaderLibrary shaders;
    std::vector<std::string> modelFiles;
    Texture* white = nullptr;        // 兜底贴图，由 Run() 持有
    Texture* flatNormal = nullptr;

    /*
    void ScanModels(const std::string& dir)
    {
        modelFiles.clear();
        std::error_code ec;
        for (auto& e : std::filesystem::directory_iterator(dir, ec))
            if (e.path().extension() == ".obj") modelFiles.push_back(e.path().string());
        std::sort(modelFiles.begin(), modelFiles.end());
    }
        */
    void ScanModels(const std::string& dir)
    {
        modelFiles.clear();
        std::error_code ec;
        for (auto& e : std::filesystem::recursive_directory_iterator(dir, ec))
        {
            if (e.is_regular_file() && e.path().extension() == ".obj")
            {
                modelFiles.push_back(e.path().string());
            }
        }
        std::sort(modelFiles.begin(), modelFiles.end());
    }

    void AddModel(const std::string& path)
    {
        auto m = std::make_unique<Model>(path, shaders.Get(0), *white, *flatNormal);
        if (!m->IsValid()) return;
        auto o = std::make_unique<SceneObject>();
        o->name = m->GetName();
        o->model = std::move(m);
        o->pos = glm::vec3(0.0f, 0.0f, 1.0f);
        objects.push_back(std::move(o));
    }
};