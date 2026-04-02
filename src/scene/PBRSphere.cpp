#include "scene/PBRSphere.h"

#include <cmath>
#include <filesystem>
#include <iostream>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"
#include "render/Texture.h"

// ── Sphere geometry generation ───────────────────────────────────
std::shared_ptr<Mesh> PBRSphere::generateSphere(int stacks, int sectors)
{
    const float PI = 3.14159265359f;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // ── Vertices ─────────────────────────────────────────────────
    for (int i = 0; i <= stacks; ++i)
    {
        float stackAngle = PI / 2.0f - static_cast<float>(i) * PI / static_cast<float>(stacks);
        float xy = cosf(stackAngle);
        float z = sinf(stackAngle);

        for (int j = 0; j <= sectors; ++j)
        {
            float sectorAngle = 2.0f * PI * static_cast<float>(j) / static_cast<float>(sectors);

            Vertex v{};
            v.Position = glm::vec3(xy * cosf(sectorAngle), z, xy * sinf(sectorAngle));
            v.Normal = glm::normalize(v.Position); // unit sphere → normal == position
            v.TexCoords = glm::vec2(static_cast<float>(j) / static_cast<float>(sectors),
                                    static_cast<float>(i) / static_cast<float>(stacks));
            v.Color = glm::vec3(1.0f); // unused by PBR shader, but Vertex requires it
            vertices.push_back(v);
        }
    }

    // ── Indices (two triangles per quad) ─────────────────────────
    for (int i = 0; i < stacks; ++i)
    {
        int k1 = i * (sectors + 1);
        int k2 = k1 + (sectors + 1);

        for (int j = 0; j < sectors; ++j, ++k1, ++k2)
        {
            if (i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != stacks - 1)
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    return std::make_shared<Mesh>(vertices, indices);
}

// ── Texture loader with fallback ─────────────────────────────────
unsigned int PBRSphere::loadTextureOrFallback(const std::string& path, unsigned int fallback)
{
    if (!std::filesystem::exists(path))
    {
        std::cerr << "PBRSphere: texture not found, using fallback → " << path << "\n";
        return fallback;
    }
    return loadTextureFromFile(path);
}

// ── Constructor ──────────────────────────────────────────────────
PBRSphere::PBRSphere(const std::string& textureDir, int stacks, int sectors)
{
    mesh_ = generateSphere(stacks, sectors);

    auto shader =
        ResourceManager::getInstance().loadShader("pbr_model", "shaders/pbr_model.vert", "shaders/pbr_model.frag");

    // Load available PBR maps from the texture directory
    unsigned int albedo    = loadTextureOrFallback(textureDir + "/rustediron2_basecolor.png",
                                                   PBRTextureMaterial::whiteTex());
    unsigned int normal    = loadTextureOrFallback(textureDir + "/rustediron2_normal.png",
                                                   PBRTextureMaterial::flatNormalTex());
    unsigned int metallic  = loadTextureOrFallback(textureDir + "/rustediron2_metallic.png",
                                                   PBRTextureMaterial::whiteTex());
    unsigned int roughness = loadTextureOrFallback(textureDir + "/rustediron2_roughness.png",
                                                   PBRTextureMaterial::whiteTex());
    unsigned int ao        = PBRTextureMaterial::whiteTex();     // rustediron set has no AO map
    unsigned int emissive  = PBRTextureMaterial::blackTex();     // no emissive

    material_ = std::make_shared<PBRTextureMaterial>(
        std::move(shader), albedo, normal, metallic, roughness, ao, emissive);
}

// ── Draw ─────────────────────────────────────────────────────────
void PBRSphere::draw(const RenderContext& ctx) const
{
    material_->bind(ctx, modelMatrix());
    mesh_->draw(GL_TRIANGLES);
    glActiveTexture(GL_TEXTURE0);
}

// ── Depth-only pass (shadow map) ─────────────────────────────────
void PBRSphere::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    mesh_->draw(GL_TRIANGLES);
}
