#include "scene/PBRCube.h"

#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"

#include "scene/Light.h"

// Reusing LitCube vertices (same as normal cube with normals/colors)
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

PBRCube::PBRCube()
{
    ResourceManager& rm = ResourceManager::getInstance();
    pbrShader = rm.loadShader("pbr_basic", "shaders/pbr.vert", "shaders/pbr.frag");
    mesh = rm.loadMesh("pbr_cube", cubeVerts, sizeof(cubeVerts), 36, cubeLayout);

    // Default basic material setup (Reddish, half metallic, somewhat smooth)
    material = std::make_shared<PBRMaterial>(glm::vec3(0.8f, 0.2f, 0.2f), 0.5f, 0.2f, 1.0f);
}

void PBRCube::update(float dt)
{
    rotation.y += dt;
    rotation.x += dt * 0.4f;
}

void PBRCube::draw(const RenderContext& ctx) const
{
    pbrShader->use();
    pbrShader->setMat4("model", modelMatrix());
    pbrShader->setMat4("view", ctx.view);
    pbrShader->setMat4("projection", ctx.projection);
    pbrShader->setVec3("viewPos", ctx.viewPos);

    if (material)
    {
        material->applyToShader(*pbrShader, "material");
    }

    // Apply lights
    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
        {
            d->applyToShader(*pbrShader, "dirLight");
        }
        else if (auto* p = dynamic_cast<PointLight*>(light.get()))
        {
            if (pointIdx < MAX_POINT_LIGHTS) // match MAX_POINT_LIGHTS in shader
            {
                p->applyToShader(*pbrShader, "pointLights[" + std::to_string(pointIdx) + "]");
                ++pointIdx;
            }
        }
    }
    pbrShader->setInt("numPointLights", pointIdx);
    pbrShader->setFloat("bloomThreshold", ctx.bloomThreshold);

    mesh->draw(GL_TRIANGLES);
}

void PBRCube::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    mesh->draw(GL_TRIANGLES);
}
