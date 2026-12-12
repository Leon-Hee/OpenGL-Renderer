#version 410 core
out vec4 FragColor;
in vec3 localPosition;
uniform sampler2D u_EquirectMap;

const vec2 invAtan = vec2(0.1591, 0.3183);

vec2 SampleSphericalMap(vec3 v)
{
    vec2 uv = vec2(atan(v.z, v.x), asin(v.y));
    uv *= invAtan;
    uv += 0.5;
    return uv;
}

void main()
{
    vec2 uv = SampleSphericalMap(normalize(localPosition));
    FragColor = vec4(texture(u_EquirectMap, uv).rgb, 1.0);
}