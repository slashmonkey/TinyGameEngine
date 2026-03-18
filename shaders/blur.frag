#version 330 core

in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D image;
uniform bool horizontal;

// 9-tap Gaussian kernel weights (sigma ≈ 2.0)
const float weight[5] = float[](0.227027, 0.194595, 0.121622, 0.054054, 0.016216);

void main()
{
    vec2 texOffset = 1.0 / textureSize(image, 0);
    vec3 result = texture(image, TexCoords).rgb * weight[0];

    if (horizontal)
    {
        for (int i = 1; i < 5; ++i)
        {
            result += texture(image, TexCoords + vec2(texOffset.x * float(i), 0.0)).rgb * weight[i];
            result += texture(image, TexCoords - vec2(texOffset.x * float(i), 0.0)).rgb * weight[i];
        }
    }
    else
    {
        for (int i = 1; i < 5; ++i)
        {
            result += texture(image, TexCoords + vec2(0.0, texOffset.y * float(i))).rgb * weight[i];
            result += texture(image, TexCoords - vec2(0.0, texOffset.y * float(i))).rgb * weight[i];
        }
    }

    FragColor = vec4(result, 1.0);
}
