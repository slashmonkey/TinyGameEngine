#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec3 VertexColor;

out vec4 FragColor;

// Samplers – set by Mesh::draw(const Shader&)
uniform sampler2D texture_diffuse1;
uniform bool      hasTexture;

// Lighting
uniform vec3 viewPos;

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
uniform DirLight dirLight;

struct PointLight {
    vec3  position;
    float constant;
    float linear;
    float quadratic;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
};
uniform PointLight pointLight;

struct Material {
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float shininess;
};
uniform Material material;

// ── Lighting ────────────────────────────────────────────────────
vec3 CalcDirLight(DirLight light, vec3 norm, vec3 viewDir, vec3 albedo) {
    vec3 lightDir   = normalize(-light.direction);
    float diff      = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    vec3 ambient  = light.ambient  * material.ambient  * albedo;
    vec3 diffuse  = light.diffuse  * diff * material.diffuse  * albedo;
    vec3 specular = light.specular * spec * material.specular;
    return ambient + diffuse + specular;
}

vec3 CalcPointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 albedo) {
    vec3 lightDir   = normalize(light.position - fragPos);
    float diff      = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float dist      = length(light.position - fragPos);
    float atten     = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    vec3 ambient  = light.ambient  * material.ambient  * albedo * atten;
    vec3 diffuse  = light.diffuse  * diff * material.diffuse  * albedo * atten;
    vec3 specular = light.specular * spec * material.specular * atten;
    return ambient + diffuse + specular;
}

void main() {
    // Choose base colour from texture or vertex colour
    vec3 albedo = hasTexture
                  ? texture(texture_diffuse1, TexCoords).rgb
                  : VertexColor;

    vec3 norm    = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = CalcDirLight(dirLight,   norm, viewDir, albedo)
                + CalcPointLight(pointLight, norm, FragPos, viewDir, albedo);

    FragColor = vec4(result, 1.0);
}
