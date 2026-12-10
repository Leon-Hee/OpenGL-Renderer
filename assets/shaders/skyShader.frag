#version 410 core
out vec4 FragColor;
in vec3 localPosition;
uniform samplerCube u_EnvMap;
void main()
{
    FragColor = vec4(texture(u_EnvMap, normalize(localPosition)).rgb, 1.0);
}