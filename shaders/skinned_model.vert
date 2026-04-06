#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 3) in vec3 aColor;
layout(location = 4) in ivec4 boneIds;
layout(location = 5) in vec4 weights;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec3 VertexColor;
out vec4 FragPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix;

const int MAX_BONES = 250;
const int MAX_BONE_INFLUENCE = 4;
uniform mat4 finalBonesMatrices[MAX_BONES];

void main()
{
    mat4 BoneTransform = mat4(0.0);
    bool hasBoneInfo = false;
    float totalWeight = 0.0;
    for(int i = 0; i < MAX_BONE_INFLUENCE; i++)
    {
        if(boneIds[i] == -1) 
            continue;
        if(boneIds[i] >= MAX_BONES) 
        {
            mat4 ident = mat4(1.0);
            BoneTransform += ident * weights[i];
            totalWeight += weights[i];
            hasBoneInfo = true;
            continue;
        }
        BoneTransform += finalBonesMatrices[boneIds[i]] * weights[i];
        totalWeight += weights[i];
        hasBoneInfo = true;
    }
    if (!hasBoneInfo)
        BoneTransform = mat4(1.0);
    else if (totalWeight > 0.0)
        BoneTransform = BoneTransform * (1.0 / totalWeight);

    vec4 totalPosition = BoneTransform * vec4(aPos, 1.0);
    vec3 totalNormal = mat3(transpose(inverse(BoneTransform))) * aNormal;

    FragPos = vec3(model * totalPosition);
    Normal = mat3(transpose(inverse(model))) * totalNormal;
    TexCoords = aTexCoords;
    VertexColor = aColor;
    FragPosLightSpace = lightSpaceMatrix * vec4(FragPos, 1.0);
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
