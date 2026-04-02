#include "scene/LampCube.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"

// Minimal unit cube — only positions, no normals/UVs needed by lamp.vert.
// clang-format off
static const float lampVerts[] = {
    -0.5f, -0.5f,  0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f,  0.5f,

    -0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
    -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,

    -0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f,

     0.5f,  0.5f,  0.5f,
     0.5f,  0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,

    -0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f, -0.5f,  0.5f,
    -0.5f, -0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,

    -0.5f,  0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
     0.5f,  0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,
};
// clang-format on

static const std::vector<VertexAttrib> lampLayout = {
    {0, 3, GL_FLOAT, 3 * sizeof(float), (void*) 0},
};

LampCube::LampCube(std::shared_ptr<PointLight> light)
    : light(std::move(light))
{
    ResourceManager& rm = ResourceManager::getInstance();
    shader = rm.loadShader("lamp", "shaders/lamp.vert", "shaders/lamp.frag");
    mesh = rm.loadMesh("lamp_cube", lampVerts, sizeof(lampVerts), 36, lampLayout);

    scale = glm::vec3(0.15f); // Small marker cube
    position = this->light->position; // Initialise from light
}

void LampCube::update(float /*dt*/)
{
    // Keep the cube sitting on the light's position if it ever moves
    position = light->position;
}

void LampCube::draw(const RenderContext& ctx) const
{
    shader->use();
    shader->setMat4("model", modelMatrix());
    shader->setMat4("view", ctx.view);
    shader->setMat4("projection", ctx.projection);

    // Glow colour matches the light's diffuse, multiplied to > 1.0 for HDR bloom
    shader->setVec3("lampColor", light->diffuse * 3.0f);
    shader->setFloat("bloomThreshold", ctx.bloomThreshold);

    mesh->draw(GL_TRIANGLES);
}
