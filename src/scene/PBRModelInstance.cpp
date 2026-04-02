#include "scene/PBRModelInstance.h"

#include <filesystem>
#include <iostream>

#include "core/ResourceManager.h"
#include "render/Texture.h"

// ── Texture loader with fallback ──────────────────────────────────────────────
unsigned int PBRModelInstance::loadTexture(const std::string& path)
{
    if (path.empty() || !std::filesystem::exists(path))
    {
        std::cerr << "PBRModelInstance: texture not found: " << path << "  (using fallback)\n";
        return 0;
    }
    return loadTextureFromFile(path);
}

// ── Constructor ───────────────────────────────────────────────────────────────
PBRModelInstance::PBRModelInstance(const std::string& modelPath, const std::string& textureDir, bool packedORM)
{
    model_ = std::make_unique<Model>(modelPath);

    auto shader =
        ResourceManager::getInstance().loadShader("pbr_model", "shaders/pbr_model.vert", "shaders/pbr_model.frag");

    unsigned int albedo, normal, metallic, roughness, ao, emissive;

    if (packedORM)
    {
        // glTF-style: baseColor, ORM (occlusion/roughness/metallic), normal
        albedo    = loadTexture(textureDir + "/lambert3SG_baseColor.png");
        metallic  = loadTexture(textureDir + "/lambert3SG_metallicRoughness.png"); // ORM packed
        normal    = loadTexture(textureDir + "/lambert3SG_normal.png");
        roughness = PBRTextureMaterial::whiteTex();
        ao        = PBRTextureMaterial::whiteTex();
        emissive  = PBRTextureMaterial::blackTex();
    }
    else
    {
        // Separate-map convention (e.g. Robo-Shiba FBX)
        albedo    = loadTexture(textureDir + "/Shiba_Base_Color.png");
        normal    = loadTexture(textureDir + "/Shiba_Normal_OpenGL.png");
        metallic  = loadTexture(textureDir + "/Shiba_Metallic.png");
        roughness = loadTexture(textureDir + "/Shiba_Roughness.png");
        ao        = loadTexture(textureDir + "/Shiba_Mixed_AO.png");
        emissive  = loadTexture(textureDir + "/Shiba_Emissive.png");
    }

    material_ = std::make_shared<PBRTextureMaterial>(
        std::move(shader), albedo, normal, metallic, roughness, ao, emissive, packedORM);
}

// ── Draw ──────────────────────────────────────────────────────────────────────
void PBRModelInstance::draw(const RenderContext& ctx) const
{
    material_->bind(ctx, modelMatrix());
    model_->drawGeometryOnly();
    glActiveTexture(GL_TEXTURE0);
}

// ── Depth-only pass ───────────────────────────────────────────────────────────
void PBRModelInstance::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    model_->drawDepth(depthShader);
}
