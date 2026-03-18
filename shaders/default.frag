#version 330 core

in vec3 vertexColor;
in vec3 fragPos;

layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

uniform float bloomThreshold;

void main()
{
    FragColor = vec4(vertexColor, 1.0);

    float luminance = dot(vertexColor, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (luminance > bloomThreshold) ? vec4(vertexColor, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
