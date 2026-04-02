#pragma once

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <string>
#include <vector>

#include "render/Mesh.h"
#include "render/Shader.h"
#include "render/Texture.h"

class Model
{
  public:
    explicit Model(const std::string& path);
    void draw(const Shader& shader) const;
    // Draw all meshes using an already-bound depth shader (shadow pass).
    void drawDepth(const Shader& depthShader) const;
    // Draw geometry only — does NOT bind any Assimp-loaded textures.
    // Use when the caller manages texture bindings externally (e.g. PBR).
    void drawGeometryOnly() const;

  private:
    std::vector<Mesh> meshes_;
    std::vector<Texture> texturesLoaded_; // dedup cache
    std::string directory_;

    void loadModel(const std::string& path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
};
