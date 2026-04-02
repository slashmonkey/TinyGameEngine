#include "scene/PBRSphere.h"

#include <cmath>
#include <filesystem>
#include <iostream>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>

#include "scene/Light.h"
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

// ── Tiny helper: 1×1 solid-color fallback texture ────────────────
unsigned int PBRSphere::createSolidTexture(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned int tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    unsigned char data[3] = {r, g, b};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return tex;
}

unsigned int PBRSphere::loadTextureOrFallback(const std::string& path, unsigned int fallback) const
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

    // Reuse the full-featured pbr_model shader (shadows, PCSS, normal mapping)
    shader_ =
        ResourceManager::getInstance().loadShader("pbr_model", "shaders/pbr_model.vert", "shaders/pbr_model.frag");

    // Fallback textures for maps that don't ship with the material
    unsigned int whiteTex = createSolidTexture(255, 255, 255); // AO fallback (fully lit)
    unsigned int blackTex = createSolidTexture(0, 0, 0);       // emissive fallback (none)
    unsigned int flatNormal = createSolidTexture(128, 128, 255); // flat normal fallback (0,0,1)

    // Load available PBR maps from the texture directory
    albedoMap_ = loadTextureOrFallback(textureDir + "/rustediron2_basecolor.png", whiteTex);
    normalMap_ = loadTextureOrFallback(textureDir + "/rustediron2_normal.png", flatNormal);
    metallicMap_ = loadTextureOrFallback(textureDir + "/rustediron2_metallic.png", whiteTex);
    roughnessMap_ = loadTextureOrFallback(textureDir + "/rustediron2_roughness.png", whiteTex);
    aoMap_ = whiteTex;     // rustediron set has no AO map
    emissiveMap_ = blackTex; // no emissive
}

// ── Draw ─────────────────────────────────────────────────────────
void PBRSphere::draw(const RenderContext& ctx) const
{
    shader_->use();

    // Transforms
    shader_->setMat4("model", modelMatrix());
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);
    shader_->setBool("packedMetallicRoughness", false);

    // Bind PBR texture maps
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, albedoMap_);
    shader_->setInt("albedoMap", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, normalMap_);
    shader_->setInt("normalMap", 1);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, metallicMap_);
    shader_->setInt("metallicMap", 2);

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, roughnessMap_);
    shader_->setInt("roughnessMap", 3);

    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_2D, aoMap_);
    shader_->setInt("aoMap", 4);

    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_2D, emissiveMap_);
    shader_->setInt("emissiveMap", 5);

    // IBL maps (units 6, 7, 8)
    bool hasIBL = (ctx.iblIrradiance != 0 && ctx.iblPrefilter != 0 && ctx.iblBrdfLUT != 0);
    shader_->setBool("useIBL", hasIBL);
    if (hasIBL)
    {
        glActiveTexture(GL_TEXTURE6);
        glBindTexture(GL_TEXTURE_CUBE_MAP, ctx.iblIrradiance);
        shader_->setInt("irradianceMap", 6);

        glActiveTexture(GL_TEXTURE7);
        glBindTexture(GL_TEXTURE_CUBE_MAP, ctx.iblPrefilter);
        shader_->setInt("prefilterMap", 7);

        glActiveTexture(GL_TEXTURE8);
        glBindTexture(GL_TEXTURE_2D, ctx.iblBrdfLUT);
        shader_->setInt("brdfLUT", 8);
    }

    // Shadow mapping
    shader_->setMat4("lightSpaceMatrix", ctx.lightSpaceMatrix);
    shader_->setInt("shadowMap", ctx.shadowMapUnit);
    shader_->setFloat("lightSize", ctx.lightSize);
    shader_->setInt("usePCSS", ctx.usePCSS ? 1 : 0);

    // Lights
    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
        {
            d->applyToShader(*shader_, "dirLight");
        }
        else if (auto* p = dynamic_cast<PointLight*>(light.get()))
        {
            if (pointIdx < MAX_POINT_LIGHTS)
            {
                p->applyToShader(*shader_, "pointLights[" + std::to_string(pointIdx) + "]");
                ++pointIdx;
            }
        }
    }
    shader_->setInt("numPointLights", pointIdx);
    shader_->setFloat("bloomThreshold", ctx.bloomThreshold);

    mesh_->draw(GL_TRIANGLES);

    glActiveTexture(GL_TEXTURE0);
}

// ── Depth-only pass (shadow map) ─────────────────────────────────
void PBRSphere::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    mesh_->draw(GL_TRIANGLES);
}
