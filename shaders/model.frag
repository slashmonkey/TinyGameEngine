#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec3 VertexColor;
in vec4 FragPosLightSpace;

layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

uniform sampler2D texture_diffuse1;
uniform bool hasTexture;
uniform sampler2D shadowMap;

// Lighting
uniform vec3 viewPos;
uniform float bloomThreshold;

struct DirLight
{
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
uniform DirLight dirLight;

struct PointLight
{
    vec3 position;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
#define MAX_POINT_LIGHTS 8
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights;

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};
uniform Material material;

// ── PCF Shadow ────────────────────────────────────────────────────
float ShadowCalculation(vec4 fragPosLS, vec3 norm, vec3 lightDir)
{
    vec3 projCoords = fragPosLS.xyz / fragPosLS.w;
    projCoords = projCoords * 0.5 + 0.5;

    if (projCoords.z > 1.0)
        return 0.0;

    float currentDepth = projCoords.z;
    float bias = max(0.005 * (1.0 - dot(norm, lightDir)), 0.001);

    float shadow = 0.0;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += (currentDepth - bias > pcfDepth) ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

// ── Lighting ────────────────────────────────────────────────────
vec3 CalcDirLight(DirLight light, vec3 norm, vec3 viewDir, vec3 albedo, float shadow)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    vec3 ambient = light.ambient * material.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * material.diffuse * albedo;
    vec3 specular = light.specular * spec * material.specular;
    return ambient + (1.0 - shadow) * (diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 albedo)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float dist = length(light.position - fragPos);
    float atten = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    vec3 ambient = light.ambient * material.ambient * albedo * atten;
    vec3 diffuse = light.diffuse * diff * material.diffuse * albedo * atten;
    vec3 specular = light.specular * spec * material.specular * atten;
    return ambient + diffuse + specular;
}

const float GAMMA = 2.2;

void main()
{
    // Texture is sRGB-encoded – convert to linear so lighting math and the
    // composite's gamma correction operate in a consistent linear colour space.
    vec3 albedo = hasTexture ? pow(texture(texture_diffuse1, TexCoords).rgb, vec3(GAMMA)) : pow(VertexColor, vec3(GAMMA));

    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 lightDir = normalize(-dirLight.direction);

    float shadow = ShadowCalculation(FragPosLightSpace, norm, lightDir);

    vec3 result = CalcDirLight(dirLight, norm, viewDir, albedo, shadow);
    for (int i = 0; i < numPointLights; ++i)
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir, albedo);

    vec3 finalColor = result;
    FragColor = vec4(finalColor, 1.0);

    // Bright-pass
    float luminance = dot(finalColor, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (luminance > bloomThreshold) ? vec4(finalColor, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
