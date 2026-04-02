#pragma once

#include <memory>
#include <string>

#include "scene/Drawable.h"
#include "scene/Model.h"
#include "render/Shader.h"

class PBRModelInstance : public Drawable
{
  public:
    // modelPath:   path to the mesh file (.fbx, .gltf, .obj …)
    // textureDir:  directory containing PBR map files
    // packedORM:   true  → metallicRoughnessMap is a glTF ORM (G=rough, B=metal)
    //              false → separate metallicMap + roughnessMap files (default)
    PBRModelInstance(const std::string& modelPath,
                     const std::string& textureDir,
                     bool packedORM = false);

    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

  private:
    std::unique_ptr<Model> model_;
    std::shared_ptr<Shader> shader_;
    bool packedORM_ = false;

    unsigned int albedoMap_ = 0;
    unsigned int normalMap_ = 0;
    unsigned int metallicMap_ = 0;  // also used as ORM map when packedORM_==true
    unsigned int roughnessMap_ = 0; // unused when packedORM_==true
    unsigned int aoMap_ = 0;
    unsigned int emissiveMap_ = 0;

    unsigned int loadTexture(const std::string& path) const;
    unsigned int whiteTex() const;
    unsigned int blackTex() const;
    unsigned int flatNormal() const;
};
