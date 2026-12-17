#version 410 core
in vec2 TexCoords;
in vec3 Normal;
in vec3 Tangent;
in vec3 WorldPosition;
in vec4 v_LightSpacePosition;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 FragNormal;

uniform vec3 u_CameraPosition;
uniform samplerCube u_PrefilterMap;
uniform float u_PrefilterMaxMip;
uniform float u_Time;

void main()
{
    vec3 N = normalize(Normal);
    vec3 V = normalize(u_CameraPosition - WorldPosition);
    float scan = sin(WorldPosition.y * 60.0 - u_Time * 4.0) * 0.5 + 0.5;
    float rim  = pow(1.0 - max(dot(N, V), 0.0), 2.0);
    // 基础色调 + 基础亮度和边缘提亮 + 扫描线
    vec3 color = vec3(1.0, 0.4118, 0.2) * (0.3 + rim * 1.5) * (0.6 + 0.4 * scan);
    FragColor = vec4(color, 1.0);
}