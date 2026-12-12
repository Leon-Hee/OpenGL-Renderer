#version 410 core

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float u_Exposure = 0.5f;

out vec4 FragColor;

// ACES 近似曲线（Narkowicz）
vec3 ACESFilm(vec3 x)
{
    float a = 2.51;
    float b = 0.03;
    float c = 2.43;
    float d = 0.59;
    float e = 0.14;
    return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

// hdr范围为[0~+∞]，使用ACES曲线缩放至0.0-1.0
// exposure控制整体亮度
// gamma负责修正屏幕2.2次方暗压
void main()
{
    vec3 hdr = texture(screenTexture, TexCoords).rgb;

    vec3 mapped = ACESFilm(hdr * u_Exposure);
    mapped = pow(mapped, vec3(1.0 / 2.2));

    FragColor = vec4(mapped, 1.0);
}