#version 330 core

in vec3 vertexColor;
in vec3 fragPos;
in vec3 normal;
in vec4 fragPosLightSpace;

layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

uniform vec3 viewPos;
uniform float bloomThreshold;
uniform sampler2D shadowMap;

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
// Returns 0.0 (fully in shadow) to 1.0 (fully lit).
// Uses a 3x3 PCF kernel for smooth shadow edges.
float ShadowCalculation(vec4 fragPosLS, vec3 norm, vec3 lightDir)
{
    // Perspective divide → NDC, then remap to [0,1] for texture lookup
    vec3 projCoords = fragPosLS.xyz / fragPosLS.w;
    projCoords = projCoords * 0.5 + 0.5;

    // Fragments outside the light frustum are always lit
    if (projCoords.z > 1.0)
        return 0.0;

    float currentDepth = projCoords.z;

    // Slope-scaled bias reduces shadow acne on surfaces oblique to the light
    float bias = max(0.005 * (1.0 - dot(norm, lightDir)), 0.001);

    // 3×3 PCF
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
    shadow /= 9.0;
    return shadow;
}

vec3 CalcDirLight(DirLight light, vec3 norm, vec3 viewDir, float shadow)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 ambient = light.ambient * material.ambient;
    vec3 diffuse = light.diffuse * (diff * material.diffuse);
    vec3 specular = light.specular * (spec * material.specular);
    // Shadow only attenuates diffuse + specular; ambient is always present
    return ambient + (1.0 - shadow) * (diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    vec3 ambient = light.ambient * material.ambient;
    vec3 diffuse = light.diffuse * (diff * material.diffuse);
    vec3 specular = light.specular * (spec * material.specular);
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

const float GAMMA = 2.2;

void main()
{
    vec3 norm = normalize(normal);
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 lightDir = normalize(-dirLight.direction);

    float shadow = ShadowCalculation(fragPosLightSpace, norm, lightDir);

    vec3 result = CalcDirLight(dirLight, norm, viewDir, shadow);
    int maxLights = min(numPointLights, MAX_POINT_LIGHTS);
    for (int i = 0; i < maxLights; ++i)
        result += CalcPointLight(pointLights[i], norm, fragPos, viewDir);

    // vertexColor is authored in sRGB space – linearize before combining with
    // lighting so the composite Reinhard + gamma step is applied only once.
    vec3 linearVC = pow(vertexColor, vec3(GAMMA));
    vec3 finalColor = result * linearVC;
    FragColor = vec4(finalColor, 1.0);

    // Bright-pass extract: retain pixel if its perceived luminance exceeds threshold
    float luminance = dot(finalColor, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (luminance > bloomThreshold) ? vec4(finalColor, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
