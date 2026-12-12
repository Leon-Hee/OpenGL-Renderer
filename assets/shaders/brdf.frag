#version 410 core
layout (location = 0) out vec2 FragColor;
in vec2 v_UV;

const float PI = 3.14159265359;

// 范德科普特序列 序列：用位运算把整数 i 的二进制反转成 [0,1) 小数
// 使用 RadicalInverse 后，采样点会分散到不同高度，避免这种规律性排列
// GLSL 4.10 没有 bitfieldReverse，用 float 版本代替
// 希望采样点尽可能均匀地覆盖采样空间，避免随机采样造成的大量聚集和空洞
// 把整数的二进制顺序反过来，再把它变成小数，然后把反转后的二进制小数转换成十进制
float RadicalInverse(uint bits)
{
    bits = (bits << 16u) | (bits >> 16u);
    bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
    bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
    bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
    bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);
    // 反转完之后 bits 是一个 0 ~ 232−1 的整数，乘以 2−32，等价于除以 232，把它映射到 [0,1)
    return float(bits) * 2.3283064365386963e-10;
}

vec2 Hammersley(uint i, uint N)
{
    return vec2(float(i) / float(N), RadicalInverse(i));
}

// D(H): 单位宏观表面上，微表面法线方向落在 H 附近单位立体角 dw 内的微表面面积总量，统计的是微表面自身的实际面积，而不是它们在宏观表面上的投影面积
// 按投影到宏观平面的面积大小来随机挑一个微面法线，那么抽到 (θ,ϕ) 附近一小块的概率，就和 D(h)cosθsinθdθdϕ 成正比
// Dcosθ 是半球上法线分布对应的立体角 PDF 形式；并且 GGX 对 ϕ 旋转对称，ϕ 和 θ 可以分离
vec3 ImportanceSampleGGX(vec2 Xi, vec3 N, float roughness)
{
    float a = roughness * roughness;
    float phi = 2.0 * PI * Xi.x;
    float cosTheta = sqrt((1.0 - Xi.y) / (1.0 + (a * a - 1.0) * Xi.y));
    float sinTheta = sqrt(1.0 - cosTheta * cosTheta);

    vec3 H = vec3(cos(phi) * sinTheta, sin(phi) * sinTheta, cosTheta);

    vec3 up        = abs(N.z) < 0.999 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0);
    vec3 tangent   = normalize(cross(up, N));
    vec3 bitangent = cross(N, tangent);
    return normalize(tangent * H.x + bitangent * H.y + N * H.z);
}

// IBL 专用的 k：a = roughness^2, k = a / 2
float GeometrySchlickGGX_IBL(float NdotX, float roughness)
{
    float a = roughness;
    float k = (a * a) / 2.0;
    return NdotX / (NdotX * (1.0 - k) + k);
}
// 几何遮蔽
float GeometrySmith_IBL(float NdotV, float NdotL, float roughness)
{
    return GeometrySchlickGGX_IBL(NdotV, roughness) *
           GeometrySchlickGGX_IBL(NdotL, roughness);
}

// 给定一个观察角度和一个粗糙度，计算 BRDF 积分中对应的 A、B 两个系数
vec2 IntegrateBRDF(float NdotV, float roughness)
{
    // 固定 N = (0,0,1)，把 V 放在 xz 平面里，只用 NdotV 就能确定
    // 这是合法的，因为 GGX BRDF 是绕法线 N 旋转对称的：结果只和 N⋅V、粗糙度有关，不和方位角有关
    // 可以随便把 N 摆到 z 轴上做积分，算出来的 A、B 系数通用
    // N·V = (0, 0, 1)(Vx, Vy, Vz) = Vz
    // Vz = N·V
    vec3 V = vec3(sqrt(1.0 - NdotV * NdotV), 0.0, NdotV);
    vec3 N = vec3(0.0, 0.0, 1.0);

    // A、B 是最终要计算的两个积分系数
    float A = 0.0;
    float B = 0.0;
    // 样本数：1024
    const uint SAMPLE_COUNT = 1024u;


    // 生成采样方向
    for (uint i = 0u; i < SAMPLE_COUNT; ++i)
    {
        vec2 Xi = Hammersley(i, SAMPLE_COUNT);
        vec3 H  = ImportanceSampleGGX(Xi, N, roughness);
        vec3 L  = normalize(2.0 * dot(V, H) * H - V);

        // N = (0, 0, 1)
        float NdotL = max(L.z, 0.0);
        float NdotH = max(H.z, 0.0);
        float VdotH = max(dot(V, H), 0.0);

        if (NdotL > 0.0)
        {
            float G     = GeometrySmith_IBL(NdotV, NdotL, roughness);
            // 目前是对半矢量 H 做重要性采样，不是直接对光照方向 L 采样，要做变量替换（雅可比变换），再和 BRDF 、PDF 合并化简
            // 目标积分（split-sum 的被积式）
            // I=∫Ω+(DGF​(N⋅L)) / (​4(N⋅V)(N⋅L)) dωL​
            // dωL = dωH / (4(V⋅H)^2)

            //I=∫(F * (G * (V⋅H)) / ((N⋅H)(N⋅V)) * p(H)) dωH


            float G_Vis = (G * VdotH) / (NdotH * NdotV);

            // F = F0 + (1 − F0)⋅Fc
            // Fc = (1 - V·H)^5
            float Fc = pow(1.0 - VdotH, 5.0);

            // F0 * ∫((1 − Fc) * GVis * p) dωH + ∫(Fc * GVis * p) dωH
            //      \       A                \   \           B      \
            A += (1.0 - Fc) * G_Vis;
            B += Fc * G_Vis;
        }
    }

    // 对所有采样结果取平均
    // 即：Monte Carlo 积分估计（很难解析算出的积分，用随机采样取平均来近似结果）
    return vec2(A, B) / float(SAMPLE_COUNT);
}

void main()
{
    // NdotV 取最小 0.001，避免除以 0
    // v_UV.x代表 NdotV
    // v_UV.y代表 Roughness
    FragColor = IntegrateBRDF(max(v_UV.x, 0.001), v_UV.y);
}