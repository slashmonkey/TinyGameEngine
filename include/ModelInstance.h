#pragma once

#include "Drawable.h"
#include "Model.h"
#include "Shader.h"
#include <memory>
#include <string>

class ModelInstance : public Drawable {
public:
  explicit ModelInstance(const std::string& modelPath);

  void update(float dt) override {}
  void draw(const RenderContext& ctx) const override;
  void drawDepth(const Shader& depthShader) const override;

private:
  std::unique_ptr<Model> model;
  std::shared_ptr<Shader> shader;
};
