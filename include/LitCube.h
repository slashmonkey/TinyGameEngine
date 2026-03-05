#pragma once

#include "Drawable.h"
#include "Material.h"
#include "Mesh.h"
#include "Shader.h"
#include <memory>

class LitCube : public Drawable {
public:
  LitCube();
  void update(float dt) override;
  void draw(const RenderContext& ctx) const override;
  void drawDepth(const Shader& depthShader) const override;

  void setMaterial(const std::shared_ptr<Material>& mat) { material = mat; }

private:
  std::shared_ptr<Mesh> mesh;
  std::shared_ptr<Shader> shader;
  std::shared_ptr<Material> material;
};
