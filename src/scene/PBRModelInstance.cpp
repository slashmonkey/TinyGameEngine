#include "scene/PBRModelInstance.h"

#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "scene/Light.h"
#include "core/ResourceManager.h"
#include "render/Texture.h"

// ── Solid-colour fallback helpers ─────────────────────────────────────────────
static unsigned int makeSolidTex(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    unsigned char px[3] = {r, g, b};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return id;
}

unsigned int PBRModelInstance::whiteTex() const
{
    return makeSolidTex(255, 255, 255);
}
unsigned int PBRModelInstance::blackTex() const
{
    return makeSolidTex(0, 0, 0);
}
unsigned int PBRModelInstance::flatNormal() const
{
    return makeSolidTex(128, 128, 255);
}

// ── Texture loader with fallback ──────────────────────────────────────────────
unsigned int PBRModelInstance::loadTexture(const std::string& path) const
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
    : packedORM_(packedORM)
{
    model_ = std::make_unique<Model>(modelPath);
    shader_ =
        ResourceManager::getInstance().loadShader("pbr_model", "shaders/pbr_model.vert", "shaders/pbr_model.frag");

    if (packedORM_)
    {
        // glTF-style: baseColor, ORM (occlusion/roughness/metallic), normal
        albedoMap_ = loadTexture(textureDir + "/lambert3SG_baseColor.png");
        metallicMap_ = loadTexture(textureDir + "/lambert3SG_metallicRoughness.png"); // ORM packed
        normalMap_ = loadTexture(textureDir + "/lambert3SG_normal.png");
        roughnessMap_ = whiteTex();
        aoMap_ = whiteTex();
        emissiveMap_ = blackTex();
    }
    else
    {
        // Separate-map convention (e.g. Robo-Shiba FBX)
        albedoMap_ = loadTexture(textureDir + "/Shiba_Base_Color.png");
        normalMap_ = loadTexture(textureDir + "/Shiba_Normal_OpenGL.png");
        metallicMap_ = loadTexture(textureDir + "/Shiba_Metallic.png");
        roughnessMap_ = loadTexture(textureDir + "/Shiba_Roughness.png");
        aoMap_ = loadTexture(textureDir + "/Shiba_Mixed_AO.png");
        emissiveMap_ = loadTexture(textureDir + "/Shiba_Emissive.png");
    }
}

// ── Draw ──────────────────────────────────────────────────────────────────────
void PBRModelInstance::draw(const RenderContext& ctx) const
{
    shader_->use();

    // Transforms
    shader_->setMat4("model", modelMatrix());
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);

    // Tell the shader which sampling mode we are using
    shader_->setBool("packedMetallicRoughness", packedORM_);

    // PBR texture maps (units 0-5)
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, albedoMap_);
    shader_->setInt("albedoMap", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, normalMap_);
    shader_->setInt("normalMap", 1);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, metallicMap_); // or ORM when packed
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

    // IBL (units 6, 7, 8)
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

    // Shadow map
    shader_->setMat4("lightSpaceMatrix", ctx.lightSpaceMatrix);
    shader_->setInt("shadowMap", ctx.shadowMapUnit);
    shader_->setFloat("lightSize", ctx.lightSize);
    shader_->setInt("usePCSS", ctx.usePCSS ? 1 : 0);

    // Lights
    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
            d->applyToShader(*shader_, "dirLight");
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

    model_->drawGeometryOnly();

    glActiveTexture(GL_TEXTURE0);
}

// ── Depth-only pass ───────────────────────────────────────────────────────────
void PBRModelInstance::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    model_->drawDepth(depthShader);
}
