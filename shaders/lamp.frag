#version 330 core

out vec4 FragColor;

uniform vec3 lampColor;

void main() {
    // Pure emissive output
    FragColor = vec4(lampColor, 1.0);
}
