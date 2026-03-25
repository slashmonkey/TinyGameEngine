#version 330 core
layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

in vec3 WorldPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

uniform sampler2D albedoMap;
uniform sampler2D normalMap;
uniform sampler2D metallicMap;
uniform sampler2D roughnessMap;
uniform sampler2D aoMap;
uniform sampler2D emissiveMap;
uniform sampler2D shadowMap;

uniform vec3 viewPos;
uniform float bloomThreshold;

struct DirectionalLight
{
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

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
uniform DirectionalLight dirLight;

const float PI = 3.14159265359;

// Calculate normal from normal map logic
vec3 getNormalFromMap()
{
    vec3 tangentNormal = texture(normalMap, TexCoords).xyz * 2.0 - 1.0;

    vec3 Q1 = dFdx(WorldPos);
    vec3 Q2 = dFdy(WorldPos);
    vec2 st1 = dFdx(TexCoords);
    vec2 st2 = dFdy(TexCoords);

    vec3 N = normalize(Normal);
    vec3 T = normalize(Q1 * st2.t - Q2 * st1.t);
    vec3 B = -normalize(cross(N, T));
    mat3 TBN = mat3(T, B, N);

    return normalize(TBN * tangentNormal);
}

// PBR functions
float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float num = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return num / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;
    float num = NdotV;
    float denom = NdotV * (1.0 - k) + k;
    return num / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// Shadow (PCF + PCSS)

uniform float lightSize;
uniform int   usePCSS;

const int POISSON_COUNT = 16;
const vec2 poissonDisk[16] = vec2[](
    vec2(-0.94201624, -0.39906216),
    vec2( 0.94558609, -0.76890725),
    vec2(-0.09418410, -0.92938870),
    vec2( 0.34495938,  0.29387760),
    vec2(-0.91588581,  0.45771432),
    vec2(-0.81544232, -0.87912464),
    vec2(-0.38277543,  0.27676845),
    vec2( 0.97484398,  0.75648379),
    vec2( 0.44323325, -0.97511554),
    vec2( 0.53742981, -0.47373420),
    vec2(-0.26496911, -0.41893023),
    vec2( 0.79197514,  0.19090188),
    vec2(-0.24188840,  0.99706507),
    vec2(-0.81409955,  0.91437590),
    vec2( 0.19984126,  0.78641367),
    vec2( 0.14383161, -0.14100790)
);

float interleavedGradientNoise(vec2 screenPos)
{
    vec3 magic = vec3(0.06711056, 0.00583715, 52.9829189);
    return fract(magic.z * fract(dot(screenPos, magic.xy)));
}

vec2 rotateSample(vec2 s, float cosA, float sinA)
{
    return vec2(s.x * cosA - s.y * sinA, s.x * sinA + s.y * cosA);
}

float findBlockerDepth(vec2 uv, float receiverDepth, float bias, float searchWidth)
{
    float angle = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cosA = cos(angle);
    float sinA = sin(angle);

    float blockerSum = 0.0;
    int   blockerCount = 0;
    vec2  texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

    for (int i = 0; i < POISSON_COUNT; ++i)
    {
        vec2  offset = rotateSample(poissonDisk[i], cosA, sinA) * searchWidth * texelSize;
        float sampleDepth = texture(shadowMap, uv + offset).r;
        if (receiverDepth - bias > sampleDepth)
        {
            blockerSum += sampleDepth;
            ++blockerCount;
        }
    }

    if (blockerCount == 0)
        return -1.0;

    return blockerSum / float(blockerCount);
}

float pcfFilter(vec2 uv, float receiverDepth, float bias, float filterRadius)
{
    float angle = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cosA = cos(angle);
    float sinA = sin(angle);

    float shadow = 0.0;
    vec2  texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

    for (int i = 0; i < POISSON_COUNT; ++i)
    {
        vec2  offset = rotateSample(poissonDisk[i], cosA, sinA) * filterRadius * texelSize;
        float sampleDepth = texture(shadowMap, uv + offset).r;
        shadow += (receiverDepth - bias > sampleDepth) ? 1.0 : 0.0;
    }

    return shadow / float(POISSON_COUNT);
}

float pcfShadow(vec2 uv, float receiverDepth, float bias)
{
    float shadow = 0.0;
    vec2  texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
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
    vec3 projCoords = fragPosLS.xyz / fragPosLS.w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0)
        return 0.0;
    float currentDepth = projCoords.z;
    float bias = max(0.005 * (1.0 - dot(norm, lightDir)), 0.001);

    if (usePCSS == 0)
        return pcfShadow(projCoords.xy, currentDepth, bias);

    // PCSS path
    float searchWidth = lightSize * currentDepth;
    float avgBlockerDepth = findBlockerDepth(projCoords.xy, currentDepth, bias, searchWidth);

    if (avgBlockerDepth < 0.0)
        return 0.0;

    float penumbraWidth = (currentDepth - avgBlockerDepth) / avgBlockerDepth * lightSize;
    penumbraWidth = max(penumbraWidth, 1.0);

    return pcfFilter(projCoords.xy, currentDepth, bias, penumbraWidth);
}

const float GAMMA = 2.2;

void main()
{
    // Sample maps
    vec3 albedo = pow(texture(albedoMap, TexCoords).rgb, vec3(GAMMA));
    float metallic = texture(metallicMap, TexCoords).r;
    float roughness = texture(roughnessMap, TexCoords).r;
    float ao = texture(aoMap, TexCoords).r;
    vec3 emissive = pow(texture(emissiveMap, TexCoords).rgb, vec3(GAMMA));

    vec3 N = getNormalFromMap();
    vec3 V = normalize(viewPos - WorldPos);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallic);

    vec3 Lo = vec3(0.0);

    // Directional Light with shadowing
    {
        vec3 L = normalize(-dirLight.direction);
        vec3 H = normalize(V + L);
        vec3 radiance = dirLight.diffuse;

        float NDF = DistributionGGX(N, H, roughness);
        float G = GeometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

        vec3 numerator = NDF * G * F;
        float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
        vec3 specular = numerator / denominator;

        vec3 kS = F;
        vec3 kD = vec3(1.0) - kS;
        kD *= 1.0 - metallic;

        float NdotL = max(dot(N, L), 0.0);
        float shadow = ShadowCalculation(FragPosLightSpace, N, L);

        Lo += (1.0 - shadow) * (kD * albedo / PI + specular) * radiance * NdotL;
    }

    // Point lights
    int maxLights = min(numPointLights, MAX_POINT_LIGHTS);
    for (int i = 0; i < maxLights; ++i)
    {
        vec3 L = normalize(pointLights[i].position - WorldPos);
        vec3 H = normalize(V + L);
        float distance = length(pointLights[i].position - WorldPos);
        float attenuation = 1.0 / (distance * distance);
        vec3 radiance = pointLights[i].diffuse * attenuation;

        float NDF = DistributionGGX(N, H, roughness);
        float G = GeometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

        vec3 numerator = NDF * G * F;
        float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
        vec3 specular = numerator / denominator;

        vec3 kS = F;
        vec3 kD = vec3(1.0) - kS;
        kD *= 1.0 - metallic;

        float NdotL = max(dot(N, L), 0.0);
        Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    }

    vec3 ambient = vec3(0.03) * albedo * ao;
    vec3 color = ambient + Lo + emissive;

    // Output raw HDR (tone-mapping + gamma done in composite)
    FragColor = vec4(color, 1.0);

    // Bright-pass extract
    float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (luminance > bloomThreshold) ? vec4(color, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
