#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 4) in ivec4 boneIds;
layout(location = 5) in vec4 weights;

uniform mat4 lightSpaceMatrix;
uniform mat4 model;

uniform int isSkinned;
const int MAX_BONES = 250;
const int MAX_BONE_INFLUENCE = 4;
uniform mat4 finalBonesMatrices[MAX_BONES];

void main()
{
    if (isSkinned == 1)
    {
        mat4 BoneTransform = mat4(0.0);
        bool hasBoneInfo = false;
        float totalWeight = 0.0;
        for (int i = 0; i < MAX_BONE_INFLUENCE; i++)
        {
            if (boneIds[i] == -1)
                continue;
            if (boneIds[i] >= MAX_BONES)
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

        gl_Position = lightSpaceMatrix * model * BoneTransform * vec4(aPos, 1.0);
    }
    else
    {
        gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
    }
}
