#version 410 core
in vec2 TexCoords;
in vec3 Normal;
in vec3 Tangent;
in vec3 WorldPosition;
in vec4 v_LightSpacePosition;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 FragNormal;

uniform sampler2D u_DiffuseTexture;

void main()
{
    vec4 a = texture(u_DiffuseTexture, TexCoords);
    FragColor = vec4(normalize(Normal) * 0.5 + 0.5, 1.0);
    FragNormal = vec4(normalize(Normal), 1.0);
}