#version 330 core

in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D hdrScene;    // full HDR scene colour (unit 10)
uniform sampler2D bloomBlur;   // blurred bright regions  (unit 11)
uniform float bloomStrength;   // additive bloom intensity [0..1+]
uniform float bloomThreshold;  // purely informational here; extraction done in scene shaders

void main()
{
    const float gamma = 2.2;

    vec3 hdrColor  = texture(hdrScene,  TexCoords).rgb;
    vec3 bloomColor = texture(bloomBlur, TexCoords).rgb;

    // Additive bloom composite
    vec3 result = hdrColor + bloomColor * bloomStrength;

    // Reinhard tone-mapping (HDR → LDR)
    result = result / (result + vec3(1.0));

    // Gamma correction
    result = pow(result, vec3(1.0 / gamma));

    FragColor = vec4(result, 1.0);
}
