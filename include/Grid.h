#pragma once

#include "Drawable.h"
#include "Mesh.h"
#include "Shader.h"

class Grid : public Drawable {
public:
  Grid(int halfSize = 10, float step = 1.0f);
  void draw(const RenderContext& ctx) const override;

private:
  Mesh mesh;
  Shader shader;
  int vertCount;
};
