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

// ── Shadow (PCF + PCSS) ──────────────────────────────────────────
// Returns 0.0 (fully lit) to 1.0 (fully in shadow).

uniform float lightSize; // virtual light size for PCSS penumbra estimation
uniform int usePCSS; // 0 = classic 3×3 PCF, 1 = PCSS

// 16-tap Poisson disk for both blocker search and PCF filtering
const int POISSON_COUNT = 16;
const vec2 poissonDisk[16] = vec2[](vec2(-0.94201624, -0.39906216),
                                    vec2(0.94558609, -0.76890725),
                                    vec2(-0.09418410, -0.92938870),
                                    vec2(0.34495938, 0.29387760),
                                    vec2(-0.91588581, 0.45771432),
                                    vec2(-0.81544232, -0.87912464),
                                    vec2(-0.38277543, 0.27676845),
                                    vec2(0.97484398, 0.75648379),
                                    vec2(0.44323325, -0.97511554),
                                    vec2(0.53742981, -0.47373420),
                                    vec2(-0.26496911, -0.41893023),
                                    vec2(0.79197514, 0.19090188),
                                    vec2(-0.24188840, 0.99706507),
                                    vec2(-0.81409955, 0.91437590),
                                    vec2(0.19984126, 0.78641367),
                                    vec2(0.14383161, -0.14100790));

// Per-fragment pseudo-random rotation to break banding artifacts
float interleavedGradientNoise(vec2 screenPos)
{
    vec3 magic = vec3(0.06711056, 0.00583715, 52.9829189);
    return fract(magic.z * fract(dot(screenPos, magic.xy)));
}

vec2 rotateSample(vec2 s, float cosA, float sinA)
{
    return vec2(s.x * cosA - s.y * sinA, s.x * sinA + s.y * cosA);
}

// Blocker search — find average depth of occluders within a search region
float findBlockerDepth(vec2 uv, float receiverDepth, float bias, float searchWidth)
{
    float angle = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cosA = cos(angle);
    float sinA = sin(angle);

    float blockerSum = 0.0;
    int blockerCount = 0;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

    for (int i = 0; i < POISSON_COUNT; ++i)
    {
        vec2 offset = rotateSample(poissonDisk[i], cosA, sinA) * searchWidth * texelSize;
        float sampleDepth = texture(shadowMap, uv + offset).r;
        if (receiverDepth - bias > sampleDepth)
        {
            blockerSum += sampleDepth;
            ++blockerCount;
        }
    }

    if (blockerCount == 0)
        return -1.0; // no blockers — fully lit

    return blockerSum / float(blockerCount);
}

// Variable-width PCF (used by PCSS)
float pcfFilter(vec2 uv, float receiverDepth, float bias, float filterRadius)
{
    float angle = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cosA = cos(angle);
    float sinA = sin(angle);

    float shadow = 0.0;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

    for (int i = 0; i < POISSON_COUNT; ++i)
    {
        vec2 offset = rotateSample(poissonDisk[i], cosA, sinA) * filterRadius * texelSize;
        float sampleDepth = texture(shadowMap, uv + offset).r;
        shadow += (receiverDepth - bias > sampleDepth) ? 1.0 : 0.0;
    }

    return shadow / float(POISSON_COUNT);
}

// Classic 3×3 PCF
float pcfShadow(vec2 uv, float receiverDepth, float bias)
{
    float shadow = 0.0;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float d = texture(shadowMap, uv + vec2(x, y) * texelSize).r;
            shadow += (receiverDepth - bias > d) ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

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

    if (usePCSS == 0)
        return pcfShadow(projCoords.xy, currentDepth, bias);

    // PCSS path
    // searchWidth must scale with receiver depth so we look in a wide enough
    // region to catch far-away blockers (e.g. the robot's head shadow).
    float searchWidth = lightSize * currentDepth;
    float avgBlockerDepth = findBlockerDepth(projCoords.xy, currentDepth, bias, searchWidth);

    if (avgBlockerDepth < 0.0)
        return 0.0; // no blockers found — fully lit

    // Classic PCSS penumbra: ratio of (receiver - blocker) / blocker * light size.
    // This correctly gives a wide penumbra when the blocker is far from the receiver
    // (e.g. head shadow) and a sharp one when it's close (e.g. foot shadow).
    float penumbraWidth = (currentDepth - avgBlockerDepth) / avgBlockerDepth * lightSize;
    penumbraWidth = max(penumbraWidth, 1.0);

    return pcfFilter(projCoords.xy, currentDepth, bias, penumbraWidth);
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
