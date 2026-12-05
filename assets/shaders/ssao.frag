#version 410 core

in vec2 TexCoords;

uniform sampler2D colorTexture;
uniform sampler2D depthTexture;
uniform sampler2D normalTexture;
uniform sampler2D noiseTexture;

uniform mat4 projection;
uniform mat4 inverseProjection;
uniform vec3 samples[64];

out vec4 FragColor;


// ==================================================
// Debug Mode
// ==================================================
//
// 0 = Original Color
// 1 = Color * SSAO
//

#define DEBUG_MODE 1


void main()
{
    // ==================================================
    // 1. Original Color
    // ==================================================

    vec3 color =
        texture(colorTexture, TexCoords).rgb;


    // ==================================================
    // 2. Depth
    // ==================================================

    float depth =
        texture(depthTexture, TexCoords).r;


    // ==================================================
    // 3. Reconstruct View-Space Position
    // ==================================================

    vec4 clipPosition =
        vec4(
            TexCoords * 2.0 - 1.0,
            depth * 2.0 - 1.0,
            1.0
        );

    vec4 viewPosition =
        inverseProjection * clipPosition;

    viewPosition /= viewPosition.w;

    vec3 position =
        viewPosition.xyz;


    // ==================================================
    // 4. Normal
    // ==================================================

    vec3 normal =
        texture(normalTexture, TexCoords).rgb;

    vec3 noise =
        texture(noiseTexture, TexCoords * 64.0).rgb;

    noise = normalize(noise);

    vec3 tangent = normalize(
        noise - normal * dot(noise, normal)
    );

    vec3 bitangent = cross(normal, tangent);

    mat3 TBN = mat3(tangent, bitangent, normal);


    // ==================================================
    // DEBUG 0 : Original Color
    // ==================================================

#if DEBUG_MODE == 0

    FragColor =
        vec4(color, 1.0);


    // ==================================================
    // DEBUG 1 : Color * SSAO
    // ==================================================

#elif DEBUG_MODE == 1

    float occlusion = 0.0;

    for (int i = 0; i < 64; ++i)
    {
        vec3 samplePosition =
            position + TBN * samples[i];

        vec4 sampleClipPosition =
            projection *
            vec4(samplePosition, 1.0);

        sampleClipPosition /=
            sampleClipPosition.w;

        vec2 sampleUV =
            sampleClipPosition.xy * 0.5 + 0.5;

        float sampleDepth =
            texture(
                depthTexture,
                sampleUV
            ).r;

        vec4 sampleViewPosition =
            vec4(
                sampleUV * 2.0 - 1.0,
                sampleDepth * 2.0 - 1.0,
                1.0
            );

        sampleViewPosition =
            inverseProjection *
            sampleViewPosition;

        sampleViewPosition /=
            sampleViewPosition.w;

        float sampleZ =
            sampleViewPosition.z;


        float rangeCheck =
            smoothstep(
                0.0,
                0.5,
                abs(position.z - sampleZ)
            );

        if (sampleZ > samplePosition.z)
        {
            occlusion += rangeCheck;
        }
    }

    occlusion /= 64.0;

    float ao =
        1.0 - occlusion;

    // FragColor = vec4(color * ao, 1.0);
    FragColor = vec4(vec3(ao), 1.0);
    // FragColor = vec4(normal * 0.5 + 0.5, 1.0);

#endif
}