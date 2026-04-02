#pragma once

#include <glm/glm.hpp>
#include <string>

#include "render/Shader.h"

struct PBRMaterial
{
    glm::vec3 albedo;
    float metallic;
    float roughness;
    float ao;

    PBRMaterial(glm::vec3 albedo, float metallic, float roughness, float ao);

    void applyToShader(const Shader& shader, const std::string& name) const;
};
