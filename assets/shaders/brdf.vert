#version 410 core
out vec2 v_UV;

invariant gl_Position;

void main()
{
    // 顶点 0,1,2 -> (0,0) (2,0) (0,2)，一个三角形盖住整个屏幕
    // 通过 gl_VertexID 直接生成三个顶点
    // 只画 3 个顶点，gl_VertexID 依次是 0、1、2
    // << 1：二进制左移 1 位，等于 ×2
    // & 2：按位与，二进制 10，只保留第二位
    vec2 pos = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
    v_UV = pos;
    // 把 0,2 范围映射到 NDC，三角形铺满屏幕
    gl_Position = vec4(pos * 2.0 - 1.0, 0.0, 1.0);
}