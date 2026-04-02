#pragma once

#include <map>
#include <memory>
#include <string>

#include "render/Mesh.h"
#include "render/Shader.h"

class ResourceManager
{
  public:
    // Using static for a simple Singleton or easy access across the engine.
    static ResourceManager& getInstance();

    // ── Shader Management ──────────────────────────────────────────
    std::shared_ptr<Shader>
    loadShader(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);
    std::shared_ptr<Shader> getShader(const std::string& name);

    // ── Mesh Management ────────────────────────────────────────────
    // We identify shared meshes by a unique string name.
    std::shared_ptr<Mesh> loadMesh(const std::string& name,
                                   const float* data,
                                   GLsizeiptr size,
                                   GLsizei vertexCount,
                                   const std::vector<VertexAttrib>& attribs);
    std::shared_ptr<Mesh> getMesh(const std::string& name);

    // Clear all resources
    void clear();

  private:
    ResourceManager() = default;
    ~ResourceManager() = default;

    std::map<std::string, std::shared_ptr<Shader>> shaders_;
    std::map<std::string, std::shared_ptr<Mesh>> meshes_;
};
