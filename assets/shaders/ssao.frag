#version 410 core

in vec2 TexCoords;

uniform sampler2D colorTexture;
uniform sampler2D depthTexture;
uniform sampler2D normalTexture;

uniform mat4 projection;

out vec4 FragColor;


// ==================================================
// Debug Mode
// ==================================================
//
// 0 = Original Color
// 1 = Normal
// 2 = View-Space Position
// 3 = SSAO
// 4 = Color * SSAO
//

#define DEBUG_MODE 3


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
        inverse(projection) * clipPosition;

    viewPosition /= viewPosition.w;

    vec3 position =
        viewPosition.xyz;


    // ==================================================
    // 4. Normal
    // ==================================================

    vec3 normal =
        texture(normalTexture, TexCoords).rgb;


    // ==================================================
    // DEBUG 0 : Original
    // ==================================================

#if DEBUG_MODE == 0

    FragColor =
        vec4(color, 1.0);


    // ==================================================
    // DEBUG 1 : Normal
    // ==================================================

#elif DEBUG_MODE == 1

    FragColor =
        vec4(normal * 0.5 + 0.5, 1.0);


    // ==================================================
    // DEBUG 2 : View-Space Position
    // ==================================================

#elif DEBUG_MODE == 2

    FragColor =
        vec4(
            position * 0.05 + 0.5,
            1.0
        );


    // ==================================================
    // DEBUG 3 : SSAO
    // ==================================================

#elif DEBUG_MODE == 3

    vec2 offsets[4] = vec2[](
        vec2( 0.005,  0.0),
        vec2(-0.005,  0.0),
        vec2( 0.0,  0.005),
        vec2( 0.0, -0.005)
    );

    float occlusion = 0.0;

    for (int i = 0; i < 4; ++i)
    {
        vec2 sampleUV =
            TexCoords + offsets[i];

        float sampleDepth =
            texture(
                depthTexture,
                sampleUV
            ).r;

        vec4 sampleClipPosition =
            vec4(
                sampleUV * 2.0 - 1.0,
                sampleDepth * 2.0 - 1.0,
                1.0
            );

        vec4 sampleViewPosition =
            inverse(projection) *
            sampleClipPosition;

        sampleViewPosition /=
            sampleViewPosition.w;

        vec3 samplePosition =
            sampleViewPosition.xyz;


        vec3 direction =
            samplePosition - position;

        float distance =
            length(direction);

        if (distance > 0.0)
        {
            direction /= distance;

            float facing =
                max(
                    dot(normal, direction),
                    0.0
                );

            if (facing > 0.0)
            {
                float rangeCheck =
                    1.0 - smoothstep(
                        0.0,
                        0.5,
                        distance
                    );

                occlusion +=
                    facing * rangeCheck;
            }
        }
    }

    occlusion /= 4.0;

    float ao =
        1.0 - occlusion;

    FragColor =
        vec4(vec3(ao), 1.0);


    // ==================================================
    // DEBUG 4 : Original Color × SSAO
    // ==================================================

#elif DEBUG_MODE == 4

    vec2 offsets[4] = vec2[](
        vec2( 0.005,  0.0),
        vec2(-0.005,  0.0),
        vec2( 0.0,  0.005),
        vec2( 0.0, -0.005)
    );

    float occlusion = 0.0;

    for (int i = 0; i < 4; ++i)
    {
        vec2 sampleUV =
            TexCoords + offsets[i];

        float sampleDepth =
            texture(
                depthTexture,
                sampleUV
            ).r;

        vec4 sampleClipPosition =
            vec4(
                sampleUV * 2.0 - 1.0,
                sampleDepth * 2.0 - 1.0,
                1.0
            );

        vec4 sampleViewPosition =
            inverse(projection) *
            sampleClipPosition;

        sampleViewPosition /=
            sampleViewPosition.w;

        vec3 samplePosition =
            sampleViewPosition.xyz;

        vec3 direction =
            samplePosition - position;

        float distance =
            length(direction);

        if (distance > 0.0)
        {
            direction /= distance;

            float facing =
                max(
                    dot(normal, direction),
                    0.0
                );

            if (facing > 0.0)
            {
                float rangeCheck =
                    1.0 - smoothstep(
                        0.0,
                        0.5,
                        distance
                    );

                occlusion +=
                    facing * rangeCheck;
            }
        }
    }

    occlusion /= 4.0;

    float ao =
        1.0 - occlusion;

    FragColor =
        vec4(color * ao, 1.0);

#endif
}