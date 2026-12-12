#version 410 core

out vec4 FragColor;
in vec3 localPosition;

uniform samplerCube u_EnvMap;
const float PI = 3.14159265359;

void main(){
    vec3 N = normalize(localPosition); // localPosition 是当前 Cubemap 面片的局部位置

    // 以N为z轴构造切平面
    vec3 up = vec3(0.0, 1.0, 0.0);
    vec3 right = normalize(cross(up, N));
    up = normalize(cross(N, right));

    vec3 irradiance = vec3(0.0); // 累加所有采样点的环境光贡献
    float sampleDelta = 0.025; // 采样的频率
    float numberSamples = 0.0; // 采样点数量

    // phi：方位角，整个XY平面，即一个完整的圆
    // theta，极角，根据方位角扫描整个半球，即只需要 PI / 2.0 个圆扫描 2PI 的范围

    for(float phi = 0.0; phi < 2.0 * PI; phi += sampleDelta) {
        for(float theta = 0.0; theta < 0.5 * PI; theta += sampleDelta) {
            // 根据phi和theta对应的向量变换规则，计算sample的位置并转换到世界坐标
            vec3 tangentSpace = vec3(sin(theta) * cos(phi), sin(theta) * sin(phi), cos(theta));
            vec3 sampleVec = tangentSpace.x * right + tangentSpace.y * up + tangentSpace.z * N;

            // cos(theta) Lambert余弦权重，光线越接近表面法线，对漫反射的贡献越大 
            //- theta = 0°：权重为 1。
            //- theta = 60°：权重为 0.5。
            //- theta = 90°：权重为 0。
            // sin(theta) 球坐标积分中的面积权重，它相当于球面上对应纬度的圆周半径，是单位球最大圆周半径的 sin(theta) 倍
            irradiance += texture(u_EnvMap, sampleVec).rgb * cos(theta) * sin(theta);
            numberSamples++;
        }
    }

    irradiance = PI * irradiance / numberSamples;

    FragColor = vec4(irradiance, 1.0);

}