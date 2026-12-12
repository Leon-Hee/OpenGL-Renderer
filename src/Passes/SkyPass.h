#pragma once
#include "RenderPass.h"
#include "../Graphics/EnvironmentMap.h"
#include "../Resources/CubeMesh.h"
#include "../Resources/Shader.h"

class SkyPass : public RenderPass
{
private:
    EnvironmentMap* m_EnvMap;
    Shader* m_Shader;
    CubeMesh* m_Cube;
public:
    SkyPass(
        EnvironmentMap* env, 
        Shader* shader, 
        CubeMesh* cube
    )
        : m_EnvMap(env), 
          m_Shader(shader), 
          m_Cube(cube) 
        {

        }
    void Execute(FrameContext& frameContext) override;
};