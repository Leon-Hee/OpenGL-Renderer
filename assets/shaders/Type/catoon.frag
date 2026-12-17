#version 410 core
in vec2 TexCoords;
in vec3 Normal;
in vec3 Tangent;
in vec3 WorldPosition;
in vec4 v_LightSpacePosition;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 FragNormal;

uniform sampler2D u_DiffuseTexture;
uniform vec3 u_CameraPosition;

struct LightData {
    int type; vec3 position; vec3 direction; vec3 color; float intensity;
    float constant; float linear; float quadratic; float innerCutoff; float outerCutoff;
};
uniform LightData u_Lights[8];
uniform int u_LightCount;

void main()
{
    vec4 albedo = texture(u_DiffuseTexture, TexCoords);
    vec3 N = normalize(Normal);
    vec3 V = normalize(u_CameraPosition - WorldPosition);

    float lit = 0.0;
    for (int i = 0; i < u_LightCount && i < 8; ++i)
    {
        LightData l = u_Lights[i];
        // 平行光为0，其余为片元指向光源
        vec3 L = (l.type == 0) ? normalize(-l.direction) : normalize(l.position - WorldPosition);
        // 衰减系数
        float att = 1.0;
        // Spot Light
        // 距离衰减：二次衰减公式 1/(c + l*d + q*d²)
        // theta：出射方向和聚光锥中心夹角的余弦
        // clamp使得在内锥亮度锁死为1.0，内锥与外锥之间平滑过渡，外锥之外为0.0
        if (l.type == 2) {
            float d = length(l.position - WorldPosition);
            att = 1.0 / (l.constant + l.linear * d + l.quadratic * d * d);
            float theta = dot(-L, normalize(l.direction));
            att *= clamp((theta - l.outerCutoff) / (l.innerCutoff - l.outerCutoff), 0.0, 1.0);
        }
        lit += max(dot(N, L), 0.0) * l.intensity * att;
    }

    // 量化为 3 档：暗 / 中 / 亮
    float band = lit > 0.6 ? 1.0 : (lit > 0.25 ? 0.65 : 0.35);

    // 边缘光
    float rim = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    rim = smoothstep(0.5, 0.8, rim);

    vec3 color = albedo.rgb * band + vec3(rim) * 0.6;
    FragColor  = vec4(color, albedo.a);
    FragNormal = vec4(N, 1.0);
}