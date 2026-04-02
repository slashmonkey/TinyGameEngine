#include "scene/Light.h"

Light::Light(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
    : ambient(ambient)
    , diffuse(diffuse)
    , specular(specular)
{
}

DirectionalLight::DirectionalLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
    : Light(ambient, diffuse, specular)
    , direction(direction)
{
}

void DirectionalLight::applyToShader(const Shader& shader, const std::string& uniformName) const
{
    shader.setVec3(uniformName + ".direction", direction);
    shader.setVec3(uniformName + ".ambient", ambient);
    shader.setVec3(uniformName + ".diffuse", diffuse);
    shader.setVec3(uniformName + ".specular", specular);
}

PointLight::PointLight(glm::vec3 position,
                       glm::vec3 ambient,
                       glm::vec3 diffuse,
                       glm::vec3 specular,
                       float constant,
                       float linear,
                       float quadratic)
    : Light(ambient, diffuse, specular)
    , position(position)
    , constant(constant)
    , linear(linear)
    , quadratic(quadratic)
{
}

void PointLight::applyToShader(const Shader& shader, const std::string& uniformName) const
{
    shader.setVec3(uniformName + ".position", position);
    shader.setVec3(uniformName + ".ambient", ambient);
    shader.setVec3(uniformName + ".diffuse", diffuse);
    shader.setVec3(uniformName + ".specular", specular);
    shader.setFloat(uniformName + ".constant", constant);
    shader.setFloat(uniformName + ".linear", linear);
    shader.setFloat(uniformName + ".quadratic", quadratic);
}
