#pragma once

#include <memory>
#include <string>

#include "scene/Drawable.h"
#include "render/Mesh.h"
#include "render/Shader.h"

class PBRSphere : public Drawable
{
  public:
    /// @param textureDir  directory containing PBR maps (albedo, normal, metallic, roughness)
    /// @param stacks      latitude subdivisions  (default 64 for a smooth sphere)
    /// @param sectors     longitude subdivisions (default 64)
    PBRSphere(const std::string& textureDir, int stacks = 64, int sectors = 64);

    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

  private:
    std::shared_ptr<Mesh> mesh_;
    std::shared_ptr<Shader> shader_;

    unsigned int albedoMap_ = 0;
    unsigned int normalMap_ = 0;
    unsigned int metallicMap_ = 0;
    unsigned int roughnessMap_ = 0;
    unsigned int aoMap_ = 0;
    unsigned int emissiveMap_ = 0;

    /// Generate a UV sphere mesh with the given subdivision level.
    static std::shared_ptr<Mesh> generateSphere(int stacks, int sectors);

    /// Create a 1×1 solid-color texture (used as fallback for missing maps).
    static unsigned int createSolidTexture(unsigned char r, unsigned char g, unsigned char b);

    /// Load a texture, returning a fallback if the file doesn't exist.
    unsigned int loadTextureOrFallback(const std::string& path, unsigned int fallback) const;
};
