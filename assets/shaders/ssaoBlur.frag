#version 410 core

in vec2 TexCoords;

uniform sampler2D colorTexture;
uniform sampler2D aoTexture;


out vec4 FragColor;

void main() {
    vec2 texel = 1.0 / vec2(textureSize(aoTexture, 0)); // 第0级MipMap即基础纹理获取像素尺寸

    float sum = 0.0;
    for(int x = -2; x < 2; x++) {
        for(int y = -2; y < 2; y++) {
            sum += texture(aoTexture, TexCoords + vec2(x, y) * texel).r;
        }
    }

    float ao = sum / 16.0;
    FragColor = vec4(texture(colorTexture, TexCoords).rgb * ao, 1.0);
}