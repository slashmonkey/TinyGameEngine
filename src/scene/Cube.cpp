#include "scene/Cube.h"

#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"

// clang-format off
static const float cubeVerts[] = {
    -0.5f, -0.5f,  0.5f,  0.90f, 0.30f, 0.35f,
     0.5f, -0.5f,  0.5f,  0.95f, 0.35f, 0.30f,
     0.5f,  0.5f,  0.5f,  1.00f, 0.40f, 0.35f,
     0.5f,  0.5f,  0.5f,  1.00f, 0.40f, 0.35f,
    -0.5f,  0.5f,  0.5f,  0.85f, 0.30f, 0.40f,
    -0.5f, -0.5f,  0.5f,  0.90f, 0.30f, 0.35f,

    -0.5f, -0.5f, -0.5f,  0.20f, 0.40f, 0.85f,
     0.5f, -0.5f, -0.5f,  0.25f, 0.45f, 0.90f,
     0.5f,  0.5f, -0.5f,  0.30f, 0.50f, 0.95f,
     0.5f,  0.5f, -0.5f,  0.30f, 0.50f, 0.95f,
    -0.5f,  0.5f, -0.5f,  0.20f, 0.40f, 0.90f,
    -0.5f, -0.5f, -0.5f,  0.20f, 0.40f, 0.85f,

    -0.5f,  0.5f,  0.5f,  0.25f, 0.85f, 0.45f,
    -0.5f,  0.5f, -0.5f,  0.30f, 0.80f, 0.40f,
    -0.5f, -0.5f, -0.5f,  0.20f, 0.75f, 0.35f,
    -0.5f, -0.5f, -0.5f,  0.20f, 0.75f, 0.35f,
    -0.5f, -0.5f,  0.5f,  0.25f, 0.80f, 0.40f,
    -0.5f,  0.5f,  0.5f,  0.25f, 0.85f, 0.45f,

     0.5f,  0.5f,  0.5f,  0.95f, 0.85f, 0.25f,
     0.5f,  0.5f, -0.5f,  0.90f, 0.80f, 0.20f,
     0.5f, -0.5f, -0.5f,  0.85f, 0.75f, 0.20f,
     0.5f, -0.5f, -0.5f,  0.85f, 0.75f, 0.20f,
     0.5f, -0.5f,  0.5f,  0.90f, 0.80f, 0.25f,
     0.5f,  0.5f,  0.5f,  0.95f, 0.85f, 0.25f,

    -0.5f, -0.5f, -0.5f,  0.95f, 0.55f, 0.20f,
     0.5f, -0.5f, -0.5f,  0.90f, 0.50f, 0.15f,
     0.5f, -0.5f,  0.5f,  0.95f, 0.60f, 0.25f,
     0.5f, -0.5f,  0.5f,  0.95f, 0.60f, 0.25f,
    -0.5f, -0.5f,  0.5f,  0.90f, 0.55f, 0.20f,
    -0.5f, -0.5f, -0.5f,  0.95f, 0.55f, 0.20f,

    -0.5f,  0.5f, -0.5f,  0.65f, 0.30f, 0.90f,
     0.5f,  0.5f, -0.5f,  0.70f, 0.35f, 0.95f,
     0.5f,  0.5f,  0.5f,  0.75f, 0.40f, 1.00f,
     0.5f,  0.5f,  0.5f,  0.75f, 0.40f, 1.00f,
    -0.5f,  0.5f,  0.5f,  0.60f, 0.30f, 0.95f,
    -0.5f,  0.5f, -0.5f,  0.65f, 0.30f, 0.90f,
};
// clang-format on

static const std::vector<VertexAttrib> cubeLayout = {
    {0, 3, GL_FLOAT, 6 * sizeof(float), (void*) 0},
    {1, 3, GL_FLOAT, 6 * sizeof(float), (void*) (3 * sizeof(float))},
};

Cube::Cube()
{
    ResourceManager& rm = ResourceManager::getInstance();
    shader = rm.loadShader("default", "shaders/default.vert", "shaders/default.frag");
    mesh = rm.loadMesh("cube", cubeVerts, sizeof(cubeVerts), 36, cubeLayout);
}

void Cube::update(float dt)
{
    rotation.y += dt;
    rotation.x += dt * 0.4f;
}

void Cube::draw(const RenderContext& ctx) const
{
    shader->use();
    shader->setMat4("model", modelMatrix());
    shader->setMat4("view", ctx.view);
    shader->setMat4("projection", ctx.projection);
    shader->setFloat("bloomThreshold", ctx.bloomThreshold);
    mesh->draw(GL_TRIANGLES);
}
