#pragma once

#include <memory>
#include <string>

#include "render/PBRTextureMaterial.h"
#include "scene/Drawable.h"
#include "scene/Model.h"

class PBRModelInstance : public Drawable
{
  public:
    // modelPath:   path to the mesh file (.fbx, .gltf, .obj …)
    // textureDir:  directory containing PBR map files
    // packedORM:   true  → metallicRoughnessMap is a glTF ORM (G=rough, B=metal)
    //              false → separate metallicMap + roughnessMap files (default)
    PBRModelInstance(const std::string& modelPath, const std::string& textureDir, bool packedORM = false);

    void update(float dt) override {}
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

    // Allow swapping the material at runtime (e.g. from DebugUI)
    void setMaterial(std::shared_ptr<PBRTextureMaterial> mat)
    {
        material_ = std::move(mat);
    }

  private:
    std::unique_ptr<Model> model_;
    std::shared_ptr<PBRTextureMaterial> material_;

    static unsigned int loadTexture(const std::string& path);
};
