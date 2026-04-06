#pragma once

#include <memory>
#include <string>

#include "render/Shader.h"
#include "scene/Drawable.h"
#include "scene/Model.h"

class ModelInstance : public Drawable
{
  public:
    explicit ModelInstance(const std::string& modelPath);

    void setTexture(const std::string& texturePath);

    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

    std::unique_ptr<Model> model_;
    std::shared_ptr<Shader> shader_;
    unsigned int diffuseTex_ = 0;
};
