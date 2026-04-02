#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <memory>
#include <string>

#include "render/Shader.h"

class Light;

// ── PBRTextureMaterial ─────────────────────────────────────────────────────
// Bundles a PBR shader together with its texture bindings (albedo, normal,
// metallic, roughness, AO, emissive) plus a packedORM flag.
//
// All GL texture-bind + uniform-upload logic lives here, so that multiple
// Drawables (PBRSphere, PBRModelInstance, …) can share the exact same
// material without duplicating ~80 lines of draw-time code.
//
// Texture unit layout (reserved by this class):
//   0 – albedo        1 – normal       2 – metallic (or packed ORM)
//   3 – roughness     4 – AO           5 – emissive
//   6 – irradiance    7 – prefilter    8 – brdfLUT
//
struct RenderContext; // forward

class PBRTextureMaterial
{
  public:
    // Construct from explicit texture IDs (caller manages loading).
    PBRTextureMaterial(std::shared_ptr<Shader> shader,
                       unsigned int albedo,
                       unsigned int normal,
                       unsigned int metallic,
                       unsigned int roughness,
                       unsigned int ao,
                       unsigned int emissive,
                       bool packedORM = false);

    // ── Core API ───────────────────────────────────────────────────
    // Activate the shader & bind all PBR textures + IBL + shadow + lights.
    // After this call the Drawable only needs to submit its geometry.
    void bind(const RenderContext& ctx, const glm::mat4& model) const;

    // Access the underlying shader (e.g. for depth-pass uniform upload).
    const Shader& shader() const
    {
        return *shader_;
    }
    std::shared_ptr<Shader> shaderPtr() const
    {
        return shader_;
    }

  private:
    std::shared_ptr<Shader> shader_;

    unsigned int albedoMap_ = 0;
    unsigned int normalMap_ = 0;
    unsigned int metallicMap_ = 0; // also ORM when packedORM_==true
    unsigned int roughnessMap_ = 0;
    unsigned int aoMap_ = 0;
    unsigned int emissiveMap_ = 0;

    bool packedORM_ = false;

    // ── Texture helpers ────────────────────────────────────────────
    static unsigned int makeSolidTex(unsigned char r, unsigned char g, unsigned char b);

  public:
    // Convenience solid-colour fallback factories
    static unsigned int whiteTex();
    static unsigned int flatNormalTex();
    static unsigned int blackTex();
};
