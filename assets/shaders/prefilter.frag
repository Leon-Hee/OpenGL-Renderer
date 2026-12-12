#version 410 core
out vec4 FragColor;
in vec3 localPosition;

uniform samplerCube u_EnvMap;
uniform float u_Roughness;
uniform float u_Resolution; // 源 cubemap 分辨率

const float PI = 3.14159265359;

// 微表面法线分布
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float temp = NdotH * NdotH * (a2 - 1.0) + 1.0;
    return a2 / (PI * temp * temp);
}

// 范德科普特序列 序列：用位运算把整数 i 的二进制反转成 [0,1) 小数
// 使用 RadicalInverse 后，采样点会分散到不同高度，避免这种规律性排列
// GLSL 4.10 没有 bitfieldReverse，用 float 版本代替
// 把整数的二进制顺序反过来，再把它变成小数，然后把反转后的二进制小数转换成十进制
float RadicalInverse(uint bits)
{
    bits = (bits << 16u) | (bits >> 16u);
    // 它们分别提取奇数位和偶数位, 然后通过移位交换相邻的 bit
    bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
    // 现在交换的粒度变成了 2 bit 一组
    bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
    // 每 4 bit 为一组进行交换
    bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
    // 每 8 bit 为一组进行交换
    bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);
    // 映射到[0，1)
    return float(bits) * 2.3283064365386963e-10;
}

// 在一个 1×1 的正方形里面，生成一个位置
// N：多少个采样点
// i：采样维度，即[0 ~ N)
// 生成的采样点会尽可能均匀地覆盖采样区域，减少聚集和空缺
vec2 Hammersley(uint i, uint N)
{
    // 返回值分别对应 x，y 分别走多少
    return vec2(float(i)/ float (N), RadicalInverse(i));

}

// GGX 重要性采样：把 [0,1]^2 的点映射成以 N 为轴的半角向量 H
// 把二维采样坐标 Xi 转换成一个符合 GGX 微表面法线分布的三维方向 H，并且让这个方向以实际表面法线 N 为中心
// 更容易得到 D 高的那些 H
vec3 ImportanceSampleGGX(vec2 Xi, vec3 N, float roughness) {
    float a = roughness * roughness;

    // 把二维采样点转换成球坐标

    // 计算方位角phi[0 - 2PI]，决定绕Z轴转动多少
    float phi = 2.0 * PI * Xi.x;

    // 希望生成的方向不是均匀分布在半球上，而是符合 GGX 的微表面法线分布，使用的就是 GGX 分布的逆向采样公式
    // GGX 分布不是均匀分布
    // 当粗糙度较低时，我们希望采样方向更多地集中在 N 附近，也就是 theta 较小的位置。
    // 当粗糙度较高时，我们希望采样方向更加分散。
    // a 很小（光滑）：很大概率算出靠近 1 的 cosTheta，H 很正
    // a 很大（粗糙）：更容易算出偏小的 cosTheta，H 歪出去
    float cosTheta = sqrt((1.0 - Xi.y) / (1.0 + (a * a - 1.0) * Xi.y));
    float sinTheta = sqrt(1.0 - cosTheta * cosTheta);

    vec3 H = vec3(cos(phi) * sinTheta, sin(phi) * sinTheta, cosTheta);


    // 向量	               作用
    // Tangent (T)	    局部 X 轴
    // Bitangent (B)	局部 Y 轴
    // Normal (N)	    局部 Z 轴
    vec3 up        = abs(N.z) < 0.999 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0);
    vec3 tangent   = normalize(cross(up, N));
    vec3 bitangent = cross(N, tangent);

    return normalize(tangent * H.x + bitangent * H.y + N * H.z);
}


// 提前计算不同粗糙度下，环境光经过微表面反射后应该呈现的结果，并存储到 Cubemap 的不同 Mip Level 中。
void main(){
    vec3 N = normalize(localPosition);
    vec3 R = N;
    vec3 V = R;   // split-sum 的 N = V = R 假设:假设观察方向与法线方向重合

    const uint SAMPLE_COUNT = 1024u; // 每个方向1024次采样
    vec3 prefiltered = vec3(0.0); // 累计采样的环境光
    float totalWeight = 0.0; // 累计权重，为了归一化

    for (uint i = 0u; i < SAMPLE_COUNT; ++i)
    {
        // 这里使用 Hammersley 序列生成低差异采样点。
        // 然后通过 GGX 重要性采样生成半程向量 H。
        vec2 Xi = Hammersley(i, SAMPLE_COUNT);
        vec3 H  = ImportanceSampleGGX(Xi, N, u_Roughness);
        // 反推入射方向L
        vec3 L  = normalize(2.0 * dot(V, H) * H - V);

        float NdotL = max(dot(N, L), 0.0);

        // 排除无效采样，如果小于等于零，说明光线位于表面背面，不参与当前积分
        if (NdotL > 0.0)
        {
            // 用 PDF 选源 cubemap 的 mip 级，抑制高亮点造成的光斑
            float NdotH = max(dot(N, H), 0.0);
            float HdotV = max(dot(H, V), 0.0);
            float D   = DistributionGGX(N, H, u_Roughness);

            // p(H) = D(H) * (N · H) 计算H的pdf
            // N·H：微表面法线相对于宏观表面的余弦投影权重
            // pdf = 概率 / 立体角
            float pdf = D * NdotH / (4.0 * HdotV) + 0.0001;

            // 计算 Cubemap 一个 Texel 对应的立体角
            // Texel：纹理采样点，纹理数据的最小单元
            // 6个面，每个面分辨率 R * R，总共Texel数量 6 * R^2
            // 整个球面立体角 4PI，平均每个Texel就是 4PI / 6R^2
            float saTexel  = 4.0 * PI / (6.0 * u_Resolution * u_Resolution);

            // 计算一次采样对应的立体角
            // saSample：当前采样点代表的立体角范围
            // 假设某个方向的 PDF 很大，说明采样点集中在这个方向附近，采样立体角范围下降
            // 反之上升
            float saSample = 1.0 / (float(SAMPLE_COUNT) * pdf + 0.0001);

            // saSample / saTexel 为一次采样覆盖的球面面积，相当于多少个原始 Texel
            // 根据采样范围选择合适的 Mipmap：
            // - 采样范围很小：使用高分辨率贴图。
            // - 采样范围很大：使用低分辨率贴图
            // Mipmap 每降低一级，图像的宽高都缩小一半，因此每个 Texel 覆盖的面积扩大 4 倍
            // saSample = 4^mipLevel * saTexel
            // mipLevel = 1 / 2 * log2(saSample / saTexel)
            float mipLevel = u_Roughness == 0.0 ? 0.0 : 0.5 * log2(saSample / saTexel);

            // 从环境 Cubemap 的 L 方向采样，并且手动指定 Mipmap 层级，乘以光照中的余弦权重
            prefiltered += textureLod(u_EnvMap, L, mipLevel).rgb * NdotL;
            // 累计权重便于归一化
            totalWeight += NdotL;
        }
    }
    FragColor = vec4(prefiltered / totalWeight, 1.0);
}