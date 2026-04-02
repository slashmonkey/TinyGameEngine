#pragma once

#include <memory>
#include <string>

#include "render/Mesh.h"
#include "render/PBRTextureMaterial.h"
#include "scene/Drawable.h"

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

    // Allow swapping the material at runtime
    void setMaterial(std::shared_ptr<PBRTextureMaterial> mat)
    {
        material_ = std::move(mat);
    }

  private:
    std::shared_ptr<Mesh> mesh_;
    std::shared_ptr<PBRTextureMaterial> material_;

    /// Generate a UV sphere mesh with the given subdivision level.
    static std::shared_ptr<Mesh> generateSphere(int stacks, int sectors);

    /// Load a texture, returning a fallback if the file doesn't exist.
    static unsigned int loadTextureOrFallback(const std::string& path, unsigned int fallback);
};
