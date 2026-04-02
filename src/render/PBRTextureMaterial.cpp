#include "render/PBRTextureMaterial.h"

#include <glad/glad.h>

#include "scene/Drawable.h" // RenderContext
#include "scene/Light.h"

// ── Static fallback textures (created once, leaked intentionally) ─────────
unsigned int PBRTextureMaterial::makeSolidTex(unsigned char r, unsigned char g, unsigned char b)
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

unsigned int PBRTextureMaterial::whiteTex()
{
    static unsigned int tex = makeSolidTex(255, 255, 255);
    return tex;
}

unsigned int PBRTextureMaterial::flatNormalTex()
{
    static unsigned int tex = makeSolidTex(128, 128, 255);
    return tex;
}

unsigned int PBRTextureMaterial::blackTex()
{
    static unsigned int tex = makeSolidTex(0, 0, 0);
    return tex;
}

// ── Constructor ───────────────────────────────────────────────────────────
PBRTextureMaterial::PBRTextureMaterial(std::shared_ptr<Shader> shader,
                                       unsigned int albedo,
                                       unsigned int normal,
                                       unsigned int metallic,
                                       unsigned int roughness,
                                       unsigned int ao,
                                       unsigned int emissive,
                                       bool packedORM)
    : shader_(std::move(shader))
    , albedoMap_(albedo)
    , normalMap_(normal)
    , metallicMap_(metallic)
    , roughnessMap_(roughness)
    , aoMap_(ao)
    , emissiveMap_(emissive)
    , packedORM_(packedORM)
{
}

// ── bind() — the single place where all PBR uniforms are uploaded ─────────
void PBRTextureMaterial::bind(const RenderContext& ctx, const glm::mat4& model) const
{
    shader_->use();

    // Transforms
    shader_->setMat4("model", model);
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);
    shader_->setBool("packedMetallicRoughness", packedORM_);

    // PBR texture maps (units 0–5)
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
}
