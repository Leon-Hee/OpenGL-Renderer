#version 410 core

in vec2 TexCoords;
in vec3 Normal;
in vec3 Tangent;
in vec3 WorldPosition;
in vec4 v_LightSpacePosition;

#define MAX_LIGHTS 8

struct LightData {
    int   type;          // 0 平行光，2 聚光灯（1 点光源已不支持）
    vec3  position;
    vec3  direction;
    vec3  color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
    float innerCutoff;   // cos 值
    float outerCutoff;
};

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 FragNormal;

uniform vec3 u_CameraPosition;
uniform float u_Roughness = 0.4;
uniform float u_Metallic = 0.0; // 金属度，描述有多像金属。0.0非金属，0.5混合，1.0金属。主要选择材质反射行为。
uniform float u_AmbientStrength;
uniform int u_HasORMMap;
uniform float u_PrefilterMaxMip;


uniform bool u_ShadowEnabled;

uniform sampler2D u_DiffuseTexture;
uniform sampler2D u_NormalTexture;
uniform sampler2D u_ShadowMap;
uniform sampler2D u_ORMMap;
uniform samplerCube u_IrradianceMap;
uniform samplerCube u_PrefilterMap;
uniform sampler2D u_BRDFLUT;


uniform LightData u_Lights[MAX_LIGHTS];
uniform int u_LightCount;

const float PI = 3.14159265359;

vec3 GetLightDir(LightData l)
{
    return (l.type == 0) ? normalize(-l.direction) : normalize(l.position - WorldPosition);
}

// 有多少微表面法线恰好朝向能够产生反射的方向
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float temp = (NdotH * NdotH) * (a2 - 1.0) + 1.0;
    return a2 / (PI * temp * temp);
}

float GeometrySchlickGGX(float NdotX, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotX / (NdotX * (1 - k) + k);
}

// 这些微表面有多少没有被其他微表面遮挡
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotL = max(dot(N, L), 0.0);
    float NdotV = max(dot(N, V), 0.0);
    return GeometrySchlickGGX(NdotL, roughness) * GeometrySchlickGGX(NdotV, roughness);
}

// 这些微表面反射光线的能力有多强
vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// 环境光用的带粗糙度的 Fresnel
vec3 FresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness) {
    return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0); 
}


// 最终直接光照结果。
// kD * Albedo / PI：Lambert 漫反射 BRDF。
// 原理：对于(fdiff * cosTheta * dw)求积分对应整个半球的漫反射，应该与kD * albedo一致，但假设完成积分，那么(cosTheta * dw)积分结果是PI，故fdiff应该是 kD * albedo.rgb / PI 。
// f_spec：Cook-Torrance 镜面 BRDF。
// radiance：光源辐射亮度。
// NdotL：入射角余弦。
// 1.0 - shadow：阴影遮挡系数，阴影区域不接收该光源的直接光照。
vec3 EvalLight(LightData l, vec3 N, vec3 V, vec3 F0, vec3 albedo,
               float metallic, float roughness, float shadow)
{
    vec3 L = GetLightDir(l);
    float attenuation = 1.0;
    float spot = 1.0;

    if (l.type == 2)
    {
        float d = length(l.position - WorldPosition);
        attenuation = 1.0 / (l.constant + l.linear * d + l.quadratic * d * d);
        float theta = dot(-L, normalize(l.direction));
        float eps   = l.innerCutoff - l.outerCutoff;
        spot = clamp((theta - l.outerCutoff) / eps, 0.0, 1.0);
    }

    vec3 radiance = l.color * l.intensity * attenuation * spot;
    vec3 H = normalize(L + V);
    float NdotL = max(dot(N, L), 0.0);
    float NdotV = max(dot(N, V), 0.0);

    float D = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3  F = FresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 spec = D * G * F / (4.0 * NdotL * NdotV + 0.0001);
    vec3 kD   = (vec3(1.0) - F) * (1.0 - metallic);
    return (kD * albedo / PI + spec) * radiance * NdotL * (1.0 - shadow);
}


void main()
{
    
    // 1. 从 Normal Map 采样 Tangent-space Normal
    vec3 tangentNormal = texture(u_NormalTexture, TexCoords).rgb;

    // 2. [0, 1] → [-1, 1]
    tangentNormal = tangentNormal * 2.0 - 1.0;

    // 3. 规范化 World-space Normal
    vec3 N = normalize(Normal);

    // 4. 重新正交化 Tangent
    vec3 T = normalize(Tangent - dot(Tangent, N) * N);

    // 5. 计算 Bitangent
    vec3 B = normalize(cross(N, T));

    // 6. 构建 TBN Matrix
    mat3 TBN = mat3(T, B, N);

    // 7. Tangent Space → World Space
    vec3 worldNormal = normalize( TBN * tangentNormal);

    
    float shadow = 0.0;


    vec3 shadowCoords = v_LightSpacePosition.xyz / v_LightSpacePosition.w;

    shadowCoords = shadowCoords * 0.5 + 0.5;

    if (u_ShadowEnabled && 
        shadowCoords.x >= 0.0 &&
        shadowCoords.x <= 1.0 &&
        shadowCoords.y >= 0.0 &&
        shadowCoords.y <= 1.0 &&
        shadowCoords.z >= 0.0 &&
        shadowCoords.z <= 1.0
    )
    {
        float currentDepth = shadowCoords.z;

        vec3 L0 = (u_LightCount > 0) ? GetLightDir(u_Lights[0]) : vec3(0.0, 1.0, 0.0);
        float NdotL = max(dot(N, L0), 0.0);
        float bias = max(0.0006 * (1.0 - NdotL), 0.0002);

        vec2 texelSize = 1.0 / vec2(textureSize(u_ShadowMap, 0));
        for (int x = -1; x <= 1; ++x)
            for (int y = -1; y <= 1; ++y)
            {
                float d = texture(u_ShadowMap, shadowCoords.xy + vec2(x, y) * texelSize).r;
                shadow += (currentDepth > d + bias) ? 1.0 : 0.0;
            }
        shadow /= 9.0;
    }

    vec4 albedo = texture(u_DiffuseTexture, TexCoords);


    float metallic = u_Metallic;
    float roughness = u_Roughness;
    if(u_HasORMMap == 1) {
        vec3 orm = texture(u_ORMMap, TexCoords).rgb;
        roughness *= orm.g;
        metallic *= orm.b;
    }

    metallic = clamp(metallic, 0.0, 1.0);
    

    // 渲染方程在直接光照下简化为：
    // Lo = (kD * albedo / PI + f_spec) * radiance * NdotL
    // 分别计算漫反射和镜面反射，再乘以入射光辐射亮度和入射角余弦。

    // F0：垂直入射时的基础反射率。
    // 非金属使用约 0.04 的基础反射率，金属使用自身的 Albedo 作为反射颜色。
    vec3 F0 = mix(vec3(0.04), albedo.rgb, metallic);

    // Roughness：控制微表面的粗糙程度。
    // 限制最小值，避免粗糙度过低时出现数值不稳定。
    roughness = clamp(roughness, 0.05, 1.0);


    // V：从当前片元指向摄像机的方向向量。
    vec3 V = normalize(u_CameraPosition - WorldPosition);

    // NdotV：法线与观察方向的点积。
    // 表示当前表面相对于摄像机的朝向。
    float NdotV = max(dot(N, V), 0.0);


    // Lo：多个光源的直接光照贡献累加。
    // 渲染方程中多个光源的贡献是线性叠加的：
    // Lo = Σ f(l,v) * Li * cosθ

    vec3 Lo = vec3(0.0);

    for (int i = 0; i < u_LightCount && i < MAX_LIGHTS; ++i)
    {
        float sh = (i == 0) ? shadow : 0.0;
        Lo += EvalLight(
            u_Lights[i],
            N,
            V,
            F0,
            albedo.rgb,
            metallic,
            roughness,
            sh
        );
    }



    // ---- IBL 环境光 = 漫反射 + 镜面 ----
    vec3 Fa_rough = FresnelSchlickRoughness(NdotV, F0, roughness);
    vec3 kS_ibl   = Fa_rough;
    vec3 kD_ibl   = (vec3(1.0) - kS_ibl) * (1.0 - metallic);

    // 漫反射：辐照度
    vec3 irradiance = texture(u_IrradianceMap, N).rgb;
    vec3 diffuseIBL = kD_ibl * irradiance * albedo.rgb;

    // 镜面：预过滤颜色 * (F * A + B)
    vec3 Rv = reflect(-V, N);
    vec3 prefilteredColor = textureLod(u_PrefilterMap, Rv, roughness * u_PrefilterMaxMip).rgb;
    vec2 brdf = texture(u_BRDFLUT, vec2(NdotV, roughness)).rg;
    vec3 specularIBL = prefilteredColor * (kS_ibl * brdf.x + brdf.y);

    vec3 ambient_rough = (diffuseIBL + specularIBL) * u_AmbientStrength;

    vec3 OutColor = ambient_rough + Lo;

    // 输出最终颜色。
    FragColor = vec4(OutColor, albedo.a);



    FragNormal = vec4(worldNormal, 1.0);
    
}