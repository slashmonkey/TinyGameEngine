#pragma once

#include <memory>

#include "scene/Drawable.h"
#include "render/Mesh.h"
#include "render/Shader.h"

class Grid : public Drawable
{
  public:
    Grid(int halfSize = 10, float step = 1.0f);
    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;

  private:
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Shader> shader;
    int vertCount;
};
