#pragma once

#include <glm/glm.hpp>
#include <string>

#include "render/Shader.h"

constexpr int MAX_POINT_LIGHTS = 8;

class Light
{
  public:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;

    Light(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
    virtual ~Light() = default;

    virtual void applyToShader(const Shader& shader, const std::string& uniformName) const = 0;
};

class DirectionalLight : public Light
{
  public:
    glm::vec3 direction;

    DirectionalLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);

    void applyToShader(const Shader& shader, const std::string& uniformName) const override;
};

class PointLight : public Light
{
  public:
    glm::vec3 position;
    float constant;
    float linear;
    float quadratic;

    PointLight(glm::vec3 position,
               glm::vec3 ambient,
               glm::vec3 diffuse,
               glm::vec3 specular,
               float constant = 1.0f,
               float linear = 0.09f,
               float quadratic = 0.032f);

    void applyToShader(const Shader& shader, const std::string& uniformName) const override;
};
