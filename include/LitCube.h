#pragma once

#include "Drawable.h"
#include "Mesh.h"
#include "Shader.h"
#include <memory>

class LitCube : public Drawable {
public:
  LitCube();
  void update(float dt) override;
  void draw(const RenderContext& ctx) const override;

private:
  std::shared_ptr<Mesh> mesh;
  std::shared_ptr<Shader> shader;
};
