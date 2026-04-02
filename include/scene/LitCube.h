#pragma once

#include <memory>

#include "scene/Drawable.h"
#include "render/Material.h"
#include "render/Mesh.h"
#include "render/Shader.h"

class LitCube : public Drawable
{
  public:
    LitCube();
    void update(float dt) override;
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

    void setMaterial(const std::shared_ptr<Material>& mat)
    {
        material = mat;
    }

  private:
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Shader> shader;
    std::shared_ptr<Material> material;
};
