#pragma once

#include "Drawable.h"
#include "Mesh.h"
#include "Shader.h"

class LitCube : public Drawable {
public:
  LitCube();
  void update(float dt) override;
  void draw(const RenderContext& ctx) const override;

private:
  Mesh mesh;
  Shader shader;
};
