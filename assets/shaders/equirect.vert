#version 410 core
layout(location = 0) in vec3 aPos;

out vec3 localPosition;

uniform mat4 u_Projection;
uniform mat4 u_View;

invariant gl_Position;

void main()
{
    localPosition = aPos;
    gl_Position = u_Projection * u_View * vec4(aPos, 1.0);
}