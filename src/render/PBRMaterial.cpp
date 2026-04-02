#include "render/PBRMaterial.h"

PBRMaterial::PBRMaterial(glm::vec3 albedo, float metallic, float roughness, float ao)
    : albedo(albedo)
    , metallic(metallic)
    , roughness(roughness)
    , ao(ao)
{
}

void PBRMaterial::applyToShader(const Shader& shader, const std::string& name) const
{
    shader.setVec3(name + ".albedo", albedo);
    shader.setFloat(name + ".metallic", metallic);
    shader.setFloat(name + ".roughness", roughness);
    shader.setFloat(name + ".ao", ao);
}
