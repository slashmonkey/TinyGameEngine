#include "core/ResourceManager.h"

ResourceManager& ResourceManager::getInstance()
{
    static ResourceManager instance;
    return instance;
}

// ── Shader Management ───────────────────────────────────────────
std::shared_ptr<Shader>
ResourceManager::loadShader(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath)
{
    // Return the existing shader if it already exists
    auto it = shaders_.find(name);
    if (it != shaders_.end())
    {
        return it->second;
    }

    // Otherwise, create a new one
    auto shader = std::make_shared<Shader>(vertexPath.c_str(), fragmentPath.c_str());
    shaders_[name] = shader;
    return shader;
}

std::shared_ptr<Shader> ResourceManager::getShader(const std::string& name)
{
    auto it = shaders_.find(name);
    if (it != shaders_.end())
    {
        return it->second;
    }
    return nullptr;
}

// ── Mesh Management ───────────────────────────────────────────
std::shared_ptr<Mesh> ResourceManager::loadMesh(const std::string& name,
                                                const float* data,
                                                GLsizeiptr size,
                                                GLsizei vertexCount,
                                                const std::vector<VertexAttrib>& attribs)
{
    // Return the existing mesh if it already exists
    auto it = meshes_.find(name);
    if (it != meshes_.end())
    {
        return it->second;
    }

    // Otherwise, create a new one
    auto mesh = std::make_shared<Mesh>(data, size, vertexCount, attribs);
    meshes_[name] = mesh;
    return mesh;
}

std::shared_ptr<Mesh> ResourceManager::getMesh(const std::string& name)
{
    auto it = meshes_.find(name);
    if (it != meshes_.end())
    {
        return it->second;
    }
    return nullptr;
}

void ResourceManager::clear()
{
    shaders_.clear();
    meshes_.clear();
}
