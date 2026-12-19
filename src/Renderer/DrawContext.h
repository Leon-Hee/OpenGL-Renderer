#pragma once
#include "../Scene/Light.h"
#include "../Core/GLInclude.h"


struct DrawContext
{
    glm::mat4 view;
    glm::mat4 projection;
    glm::mat4 lightSpaceMatrix;

    unsigned int shadowMap;

    const std::vector<Light>* lights;

    bool shadowEnabled = true;
    bool ssaoEnabled = true;
    bool depthPrepassEbabled = true;
    
};
