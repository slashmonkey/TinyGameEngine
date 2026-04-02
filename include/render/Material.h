#pragma once

#include <glm/glm.hpp>
#include <string>

#include "render/Shader.h"

struct Material
{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;

    Material(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess)
        : ambient(ambient)
        , diffuse(diffuse)
        , specular(specular)
        , shininess(shininess)
    {
    }

    void applyToShader(const Shader& shader, const std::string& name) const
    {
        shader.setVec3(name + ".ambient", ambient);
        shader.setVec3(name + ".diffuse", diffuse);
        shader.setVec3(name + ".specular", specular);
        shader.setFloat(name + ".shininess", shininess);
    }
};
