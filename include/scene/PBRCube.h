#pragma once

#include <memory>

#include "render/Mesh.h"
#include "render/PBRMaterial.h"
#include "render/Shader.h"
#include "scene/Drawable.h"

class PBRCube : public Drawable
{
  public:
    PBRCube();
    void update(float dt) override;
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

    void setMaterial(const std::shared_ptr<PBRMaterial>& mat)
    {
        material = mat;
    }

  private:
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Shader> pbrShader;
    std::shared_ptr<PBRMaterial> material;
};
