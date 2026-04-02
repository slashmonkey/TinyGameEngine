#version 330 core
layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 BrightColor;

in vec3 WorldPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

uniform sampler2D   albedoMap;
uniform sampler2D   normalMap;
uniform sampler2D   metallicMap;   // separate metallic (R) OR packed glTF ORM (G=rough, B=metal)
uniform sampler2D   roughnessMap;  // used only when packedMetallicRoughness == false
uniform sampler2D   aoMap;
uniform sampler2D   emissiveMap;
uniform sampler2D   shadowMap;

// When true: metallicMap holds a packed glTF ORM texture
//   roughness = metallicMap.g,  metallic = metallicMap.b
// When false: roughnessMap.r = roughness,  metallicMap.r = metallic (separate maps)
uniform bool packedMetallicRoughness;

// IBL
uniform samplerCube irradianceMap;
uniform samplerCube prefilterMap;
uniform sampler2D   brdfLUT;
uniform bool        useIBL;

uniform vec3  viewPos;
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
    vec3  position;
    float constant;
    float linear;
    float quadratic;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
};

#define MAX_POINT_LIGHTS 8
uniform PointLight     pointLights[MAX_POINT_LIGHTS];
uniform int            numPointLights;
uniform DirectionalLight dirLight;

const float PI = 3.14159265359;

// ── Normal mapping ────────────────────────────────────────────────────────────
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

// ── PBR helpers ───────────────────────────────────────────────────────────────
float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float d = (max(dot(N,H),0.0) * max(dot(N,H),0.0)) * (a2 - 1.0) + 1.0;
    return a2 / (PI * d * d);
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / (NdotV * (1.0 - k) + k);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    return GeometrySchlickGGX(max(dot(N,V),0.0), roughness)
         * GeometrySchlickGGX(max(dot(N,L),0.0), roughness);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// Roughness-aware Fresnel for IBL (Lazarov 2013 / UE4 variant)
vec3 fresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness)
{
    return F0 + (max(vec3(1.0 - roughness), F0) - F0)
              * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// ── Shadow (PCF + PCSS) ───────────────────────────────────────────────────────
uniform float lightSize;
uniform int   usePCSS;

const int  POISSON_COUNT = 16;
const vec2 poissonDisk[16] = vec2[](
    vec2(-0.94201624,-0.39906216), vec2( 0.94558609,-0.76890725),
    vec2(-0.09418410,-0.92938870), vec2( 0.34495938, 0.29387760),
    vec2(-0.91588581, 0.45771432), vec2(-0.81544232,-0.87912464),
    vec2(-0.38277543, 0.27676845), vec2( 0.97484398, 0.75648379),
    vec2( 0.44323325,-0.97511554), vec2( 0.53742981,-0.47373420),
    vec2(-0.26496911,-0.41893023), vec2( 0.79197514, 0.19090188),
    vec2(-0.24188840, 0.99706507), vec2(-0.81409955, 0.91437590),
    vec2( 0.19984126, 0.78641367), vec2( 0.14383161,-0.14100790)
);

float interleavedGradientNoise(vec2 p)
{
    vec3 m = vec3(0.06711056, 0.00583715, 52.9829189);
    return fract(m.z * fract(dot(p, m.xy)));
}

vec2 rotateSample(vec2 s, float cosA, float sinA)
{
    return vec2(s.x*cosA - s.y*sinA, s.x*sinA + s.y*cosA);
}

float findBlockerDepth(vec2 uv, float depth, float bias, float searchW)
{
    float a = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cA = cos(a), sA = sin(a);
    vec2 ts = 1.0 / vec2(textureSize(shadowMap, 0));
    float sum = 0.0; int cnt = 0;
    for (int i = 0; i < POISSON_COUNT; ++i)
    {
        float d = texture(shadowMap, uv + rotateSample(poissonDisk[i],cA,sA)*searchW*ts).r;
        if (depth - bias > d) { sum += d; cnt++; }
    }
    return cnt == 0 ? -1.0 : sum / float(cnt);
}

float pcfFilter(vec2 uv, float depth, float bias, float fr)
{
    float a = interleavedGradientNoise(gl_FragCoord.xy) * 6.283185;
    float cA = cos(a), sA = sin(a);
    vec2 ts = 1.0 / vec2(textureSize(shadowMap, 0));
    float s = 0.0;
    for (int i = 0; i < POISSON_COUNT; ++i)
        s += (depth - bias > texture(shadowMap, uv + rotateSample(poissonDisk[i],cA,sA)*fr*ts).r)
             ? 1.0 : 0.0;
    return s / float(POISSON_COUNT);
}

float pcfShadow(vec2 uv, float depth, float bias)
{
    float s = 0.0;
    vec2 ts = 1.0 / vec2(textureSize(shadowMap, 0));
    for (int x = -1; x <= 1; ++x)
        for (int y = -1; y <= 1; ++y)
            s += (depth - bias > texture(shadowMap, uv + vec2(x,y)*ts).r) ? 1.0 : 0.0;
    return s / 9.0;
}

float ShadowCalculation(vec4 fragLS, vec3 norm, vec3 lightDir)
{
    vec3 p = fragLS.xyz / fragLS.w * 0.5 + 0.5;
    if (p.z > 1.0) return 0.0;
    float bias = max(0.005*(1.0 - dot(norm, lightDir)), 0.001);
    if (usePCSS == 0) return pcfShadow(p.xy, p.z, bias);
    float avgB = findBlockerDepth(p.xy, p.z, bias, lightSize * p.z);
    if (avgB < 0.0) return 0.0;
    float pw = max((p.z - avgB) / avgB * lightSize, 1.0);
    return pcfFilter(p.xy, p.z, bias, pw);
}

const float GAMMA = 2.2;
const int   MAX_PREFILTER_LOD = 4;

void main()
{
    // ── Sample maps ───────────────────────────────────────────────────────
    vec3 albedo = pow(texture(albedoMap, TexCoords).rgb, vec3(GAMMA));
    float metallic, roughness;
    if (packedMetallicRoughness)
    {
        // glTF ORM: occlusion=R, roughness=G, metallic=B
        vec3 orm = texture(metallicMap, TexCoords).rgb;
        roughness = orm.g;
        metallic = orm.b;
    }
    else
    {
        metallic = texture(metallicMap, TexCoords).r;
        roughness = texture(roughnessMap, TexCoords).r;
    }
    float ao = texture(aoMap, TexCoords).r;
    vec3 emissive = pow(texture(emissiveMap, TexCoords).rgb, vec3(GAMMA));

    vec3 N = getNormalFromMap();
    vec3 V = normalize(viewPos - WorldPos);
    vec3 R = reflect(-V, N);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    // ── Direct lighting (Lo) ──────────────────────────────────────────────
    vec3 Lo = vec3(0.0);

    // Directional light with shadow
    {
        vec3 L = normalize(-dirLight.direction);
        vec3 H = normalize(V + L);
        vec3 radiance = dirLight.diffuse;
        float NDF = DistributionGGX(N, H, roughness);
        float G = GeometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H,V),0.0), F0);
        vec3 spec = NDF * G * F / (4.0 * max(dot(N,V),0.0) * max(dot(N,L),0.0) + 1e-4);
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        float shadow = ShadowCalculation(FragPosLightSpace, N, L);
        Lo += (1.0 - shadow) * (kD * albedo / PI + spec) * radiance * max(dot(N,L),0.0);
    }

    // Point lights
    int maxL = min(numPointLights, MAX_POINT_LIGHTS);
    for (int i = 0; i < maxL; ++i)
    {
        vec3 L = normalize(pointLights[i].position - WorldPos);
        vec3 H = normalize(V + L);
        float dist = length(pointLights[i].position - WorldPos);
        vec3 radiance = pointLights[i].diffuse / (dist * dist);
        float NDF = DistributionGGX(N, H, roughness);
        float G = GeometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H,V),0.0), F0);
        vec3 spec = NDF * G * F / (4.0 * max(dot(N,V),0.0) * max(dot(N,L),0.0) + 1e-4);
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        Lo += (kD * albedo / PI + spec) * radiance * max(dot(N,L),0.0);
    }

    // ── Ambient / IBL ─────────────────────────────────────────────────────
    vec3 ambient;
    if (useIBL)
    {
        // Fresnel from N·V (with roughness bias so rough metals don't over-brighten)
        vec3 F = fresnelSchlickRoughness(max(dot(N, V), 0.0), F0, roughness);

        // Diffuse – irradiance map
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        vec3 irradiance = texture(irradianceMap, N).rgb;
        vec3 diffuse = irradiance * albedo;

        // Specular – prefilter + BRDF LUT (split-sum)
        float lod = roughness * float(MAX_PREFILTER_LOD);
        vec3 prefiltColour = textureLod(prefilterMap, R, lod).rgb;
        vec2 brdf = texture(brdfLUT, vec2(max(dot(N,V),0.0), roughness)).rg;
        vec3 specular = prefiltColour * (F * brdf.x + brdf.y);

        ambient = (kD * diffuse + specular) * ao;
    }
    else
    {
        // Flat fallback when IBL maps haven't loaded
        ambient = vec3(0.03) * albedo * ao;
    }

    vec3 color = ambient + Lo + emissive;

    FragColor = vec4(color, 1.0);

    float lum = dot(color, vec3(0.2126, 0.7152, 0.0722));
    BrightColor = (lum > bloomThreshold) ? vec4(color, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
