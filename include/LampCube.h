#pragma once

#include <memory>

#include "Drawable.h"
#include "Light.h"
#include "Mesh.h"
#include "Shader.h"

class LampCube : public Drawable
{
  public:
    explicit LampCube(std::shared_ptr<PointLight> light);

    void update(float dt) override;
    void draw(const RenderContext& ctx) const override;

  private:
    std::shared_ptr<PointLight> light;
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Shader> shader;
};
