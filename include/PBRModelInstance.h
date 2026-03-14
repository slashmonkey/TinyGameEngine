#pragma once

#include <memory>
#include <string>

#include "Drawable.h"
#include "Model.h"
#include "Shader.h"

class PBRModelInstance : public Drawable
{
  public:
    PBRModelInstance(const std::string& modelPath, const std::string& textureDir);

    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

  private:
    std::unique_ptr<Model> model_;
    std::shared_ptr<Shader> shader_;
    
    unsigned int albedoMap_ = 0;
    unsigned int normalMap_ = 0;
    unsigned int metallicMap_ = 0;
    unsigned int roughnessMap_ = 0;
    unsigned int aoMap_ = 0;
    unsigned int emissiveMap_ = 0;
    
    unsigned int loadTexture(const std::string& path) const;
};
