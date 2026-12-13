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

void main()
{
    vec3 N = normalize(Normal);
    vec3 V = normalize(u_CameraPosition - WorldPosition);

    float ior = 1.5;
    vec3 R  = reflect(-V, N);
    vec3 Rf = refract(-V, N, 1.0 / ior);

    vec3 refl = textureLod(u_PrefilterMap, R,  0.0).rgb;
    vec3 refr = textureLod(u_PrefilterMap, Rf, 0.0).rgb;

    float F0 = pow((1.0 - ior) / (1.0 + ior), 2.0);          // ≈0.04
    float F  = F0 + (1.0 - F0) * pow(1.0 - max(dot(N, V), 0.0), 5.0);

    vec3 color = mix(refr * vec3(0.9, 0.95, 1.0), refl, F);  // 略带冷色
    FragColor  = vec4(color, 1.0);
    FragNormal = vec4(N, 1.0);
}