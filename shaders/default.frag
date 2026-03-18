#version 330 core

in vec3 vertexColor;
in vec3 fragPos;

layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

uniform float bloomThreshold;

const float GAMMA = 2.2;

void main()
{
    vec3 linearVC = pow(vertexColor, vec3(GAMMA));
    FragColor = vec4(linearVC, 1.0);

    float luminance = dot(linearVC, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (luminance > bloomThreshold) ? vec4(linearVC, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
