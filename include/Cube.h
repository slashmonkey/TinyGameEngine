#pragma once

#include "Drawable.h"
#include "Mesh.h"
#include "Shader.h"

class Cube : public Drawable {
public:
  Cube();
  void update(float dt) override;
  void draw(const RenderContext& ctx) const override;

private:
  Mesh mesh;
  Shader shader;
};
