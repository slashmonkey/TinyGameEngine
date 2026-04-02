#pragma once

#include <memory>

#include "scene/Drawable.h"
#include "render/Mesh.h"
#include "render/Shader.h"

class Cube : public Drawable
{
  public:
    Cube();
    void update(float dt) override;
    void draw(const RenderContext& ctx) const override;

  private:
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Shader> shader;
};
