#include "scene/LitCube.h"

#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"

#include "scene/Light.h"

// clang-format off
static const float cubeVerts[] = {
    -0.50f, -0.50f,  0.50f,  0.90f,  0.30f,  0.35f,   0.00f,  0.00f,  1.00f,
     0.50f, -0.50f,  0.50f,  0.95f,  0.35f,  0.30f,   0.00f,  0.00f,  1.00f,
     0.50f,  0.50f,  0.50f,  1.00f,  0.40f,  0.35f,   0.00f,  0.00f,  1.00f,
     0.50f,  0.50f,  0.50f,  1.00f,  0.40f,  0.35f,   0.00f,  0.00f,  1.00f,
    -0.50f,  0.50f,  0.50f,  0.85f,  0.30f,  0.40f,   0.00f,  0.00f,  1.00f,
    -0.50f, -0.50f,  0.50f,  0.90f,  0.30f,  0.35f,   0.00f,  0.00f,  1.00f,

    -0.50f, -0.50f, -0.50f,  0.20f,  0.40f,  0.85f,   0.00f,  0.00f, -1.00f,
     0.50f, -0.50f, -0.50f,  0.25f,  0.45f,  0.90f,   0.00f,  0.00f, -1.00f,
     0.50f,  0.50f, -0.50f,  0.30f,  0.50f,  0.95f,   0.00f,  0.00f, -1.00f,
     0.50f,  0.50f, -0.50f,  0.30f,  0.50f,  0.95f,   0.00f,  0.00f, -1.00f,
    -0.50f,  0.50f, -0.50f,  0.20f,  0.40f,  0.90f,   0.00f,  0.00f, -1.00f,
    -0.50f, -0.50f, -0.50f,  0.20f,  0.40f,  0.85f,   0.00f,  0.00f, -1.00f,

    -0.50f,  0.50f,  0.50f,  0.25f,  0.85f,  0.45f,  -1.00f,  0.00f,  0.00f,
    -0.50f,  0.50f, -0.50f,  0.30f,  0.80f,  0.40f,  -1.00f,  0.00f,  0.00f,
    -0.50f, -0.50f, -0.50f,  0.20f,  0.75f,  0.35f,  -1.00f,  0.00f,  0.00f,
    -0.50f, -0.50f, -0.50f,  0.20f,  0.75f,  0.35f,  -1.00f,  0.00f,  0.00f,
    -0.50f, -0.50f,  0.50f,  0.25f,  0.80f,  0.40f,  -1.00f,  0.00f,  0.00f,
    -0.50f,  0.50f,  0.50f,  0.25f,  0.85f,  0.45f,  -1.00f,  0.00f,  0.00f,

     0.50f,  0.50f,  0.50f,  0.95f,  0.85f,  0.25f,   1.00f,  0.00f,  0.00f,
     0.50f,  0.50f, -0.50f,  0.90f,  0.80f,  0.20f,   1.00f,  0.00f,  0.00f,
     0.50f, -0.50f, -0.50f,  0.85f,  0.75f,  0.20f,   1.00f,  0.00f,  0.00f,
     0.50f, -0.50f, -0.50f,  0.85f,  0.75f,  0.20f,   1.00f,  0.00f,  0.00f,
     0.50f, -0.50f,  0.50f,  0.90f,  0.80f,  0.25f,   1.00f,  0.00f,  0.00f,
     0.50f,  0.50f,  0.50f,  0.95f,  0.85f,  0.25f,   1.00f,  0.00f,  0.00f,

    -0.50f, -0.50f, -0.50f,  0.95f,  0.55f,  0.20f,   0.00f, -1.00f,  0.00f,
     0.50f, -0.50f, -0.50f,  0.90f,  0.50f,  0.15f,   0.00f, -1.00f,  0.00f,
     0.50f, -0.50f,  0.50f,  0.95f,  0.60f,  0.25f,   0.00f, -1.00f,  0.00f,
     0.50f, -0.50f,  0.50f,  0.95f,  0.60f,  0.25f,   0.00f, -1.00f,  0.00f,
    -0.50f, -0.50f,  0.50f,  0.90f,  0.55f,  0.20f,   0.00f, -1.00f,  0.00f,
    -0.50f, -0.50f, -0.50f,  0.95f,  0.55f,  0.20f,   0.00f, -1.00f,  0.00f,

    -0.50f,  0.50f, -0.50f,  0.65f,  0.30f,  0.90f,   0.00f,  1.00f,  0.00f,
     0.50f,  0.50f, -0.50f,  0.70f,  0.35f,  0.95f,   0.00f,  1.00f,  0.00f,
     0.50f,  0.50f,  0.50f,  0.75f,  0.40f,  1.00f,   0.00f,  1.00f,  0.00f,
     0.50f,  0.50f,  0.50f,  0.75f,  0.40f,  1.00f,   0.00f,  1.00f,  0.00f,
    -0.50f,  0.50f,  0.50f,  0.60f,  0.30f,  0.95f,   0.00f,  1.00f,  0.00f,
    -0.50f,  0.50f, -0.50f,  0.65f,  0.30f,  0.90f,   0.00f,  1.00f,  0.00f,
};
// clang-format on

static const std::vector<VertexAttrib> cubeLayout = {
    {0, 3, GL_FLOAT, 9 * sizeof(float), (void*) 0},
    {1, 3, GL_FLOAT, 9 * sizeof(float), (void*) (3 * sizeof(float))},
    {2, 3, GL_FLOAT, 9 * sizeof(float), (void*) (6 * sizeof(float))},
};

LitCube::LitCube()
{
    ResourceManager& rm = ResourceManager::getInstance();
    shader = rm.loadShader("lit", "shaders/lit.vert", "shaders/lit.frag");
    mesh = rm.loadMesh("lit_cube", cubeVerts, sizeof(cubeVerts), 36, cubeLayout);

    // Default material (Emerald-ish)
    material = std::make_shared<Material>(glm::vec3(0.0215f, 0.1745f, 0.0215f),
                                          glm::vec3(0.07568f, 0.61424f, 0.07568f),
                                          glm::vec3(0.633f, 0.727811f, 0.633f),
                                          32.0f);
}

void LitCube::update(float dt)
{
    rotation.y += dt;
    rotation.x += dt * 0.4f;
}

void LitCube::draw(const RenderContext& ctx) const
{
    shader->use();
    shader->setMat4("model", modelMatrix());
    shader->setMat4("view", ctx.view);
    shader->setMat4("projection", ctx.projection);
    shader->setVec3("viewPos", ctx.viewPos);

    // Shadow map
    shader->setMat4("lightSpaceMatrix", ctx.lightSpaceMatrix);
    shader->setInt("shadowMap", ctx.shadowMapUnit);
    shader->setFloat("lightSize", ctx.lightSize);
    shader->setInt("usePCSS", ctx.usePCSS ? 1 : 0);

    if (material)
    {
        material->applyToShader(*shader, "material");
    }

    // Apply lights by type using their own applyToShader methods.
    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
        {
            d->applyToShader(*shader, "dirLight");
        }
        else if (auto* p = dynamic_cast<PointLight*>(light.get()))
        {
            if (pointIdx < MAX_POINT_LIGHTS)
            {
                p->applyToShader(*shader, "pointLights[" + std::to_string(pointIdx) + "]");
                ++pointIdx;
            }
        }
    }
    shader->setInt("numPointLights", pointIdx);
    shader->setFloat("bloomThreshold", ctx.bloomThreshold);

    mesh->draw(GL_TRIANGLES);
}

void LitCube::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    mesh->draw(GL_TRIANGLES);
}
