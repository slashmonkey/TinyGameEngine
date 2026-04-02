#include "scene/Model.h"

#include <cfloat>
#include <filesystem>
#include <iostream>
#include <string>
#include <unordered_map>

// ── Path resolution ───────────────────────────────────────────────
// FBX files exported from Windows embed absolute paths like
// "C:\...\mannequin_texture.png". Strip everything before the last
// slash/backslash and search next to the model file (and in ../Textures).
static std::string resolveTexturePath(const std::string& rawPath, const std::string& modelDir)
{
    // Extract filename only
    std::string filename = rawPath;
    size_t sep = filename.find_last_of("/\\");
    if (sep != std::string::npos)
        filename = filename.substr(sep + 1);

    // Search locations, return first that exists on disk
    std::string candidates[] = {
        modelDir + "/" + filename,
        modelDir + "/../Textures/" + filename,
        modelDir + "/../textures/" + filename,
        filename, // relative to CWD fallback
    };
    for (const auto& c : candidates)
        if (std::filesystem::exists(c))
            return c;

    return rawPath;
}

static std::unordered_map<std::string, unsigned int> s_texCache;

static unsigned int cachedLoad(const std::string& path)
{
    auto it = s_texCache.find(path);
    if (it != s_texCache.end())
        return it->second;
    unsigned int id = loadTextureFromFile(path);
    s_texCache[path] = id;
    return id;
}

Model::Model(const std::string& path)
{
    loadModel(path);
}

void Model::draw(const Shader& shader) const
{
    if (meshes_.empty())
    {
        std::cerr << "[Model] draw() called but no meshes were loaded!\n";
        return;
    }
    for (const auto& mesh : meshes_)
        mesh.draw(shader);
}

void Model::drawDepth(const Shader& depthShader) const
{
    for (const auto& mesh : meshes_)
        mesh.draw(GL_TRIANGLES);
}

void Model::drawGeometryOnly() const
{
    for (const auto& mesh : meshes_)
        mesh.draw(GL_TRIANGLES);
}

void Model::loadModel(const std::string& path)
{
    Assimp::Importer importer;

    // aiProcess_PreTransformVertices – bakes all node/bone transforms into
    // vertex positions. Critical for FBX files where geometry sits under
    // animated skeleton nodes that are NOT at the origin.
    unsigned int flags =
        aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals | aiProcess_PreTransformVertices;

    const aiScene* scene = importer.ReadFile(path, flags);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cerr << "[Model] Assimp error: " << importer.GetErrorString() << "\n";
        return;
    }

    directory_ = path.substr(0, path.find_last_of('/'));
    processNode(scene->mRootNode, scene);

    // AABB debug output so we can tell how large / where the model is
    glm::vec3 bbMin(FLT_MAX), bbMax(-FLT_MAX);
    for (unsigned int m = 0; m < scene->mNumMeshes; m++)
    {
        for (unsigned int v = 0; v < scene->mMeshes[m]->mNumVertices; v++)
        {
            auto& p = scene->mMeshes[m]->mVertices[v];
            bbMin = glm::min(bbMin, glm::vec3(p.x, p.y, p.z));
            bbMax = glm::max(bbMax, glm::vec3(p.x, p.y, p.z));
        }
    }
    std::cout << "[Model] Loaded: " << path << "\n"
              << "        meshes=" << meshes_.size() << "  AABB min=(" << bbMin.x << "," << bbMin.y << "," << bbMin.z
              << ")"
              << "  max=(" << bbMax.x << "," << bbMax.y << "," << bbMax.z << ")\n";
}

void Model::processNode(aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
        meshes_.push_back(processMesh(scene->mMeshes[node->mMeshes[i]], scene));
    for (unsigned int i = 0; i < node->mNumChildren; i++)
        processNode(node->mChildren[i], scene);
}

Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;

    // ── Vertices ─────────────────────────────────────────────────
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex v;
        v.Position = {mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z};
        v.Normal = mesh->HasNormals() ? glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z)
                                      : glm::vec3(0.f, 1.f, 0.f);
        v.TexCoords = mesh->mTextureCoords[0] ? glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y)
                                              : glm::vec2(0.f);
        v.Color = mesh->HasVertexColors(0)
                      ? glm::vec3(mesh->mColors[0][i].r, mesh->mColors[0][i].g, mesh->mColors[0][i].b)
                      : glm::vec3(1.f);
        vertices.push_back(v);
    }

    // ── Indices ──────────────────────────────────────────────────
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        const aiFace& face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    // ── Textures from material ────────────────────────────────────
    if (mesh->mMaterialIndex < scene->mNumMaterials)
    {
        aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];

        auto loadMaps = [&](aiTextureType aiType, const std::string& typeName)
        {
            for (unsigned int i = 0; i < mat->GetTextureCount(aiType); i++)
            {
                aiString str;
                mat->GetTexture(aiType, i, &str);
                std::string resolved = resolveTexturePath(str.C_Str(), directory_);

                // Dedup within this model
                bool found = false;
                for (const auto& t : texturesLoaded_)
                {
                    if (t.path == resolved)
                    {
                        textures.push_back(t);
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    Texture tex{cachedLoad(resolved), typeName, resolved};
                    textures.push_back(tex);
                    texturesLoaded_.push_back(tex);
                }
            }
        };

        loadMaps(aiTextureType_DIFFUSE, "texture_diffuse");
        loadMaps(aiTextureType_SPECULAR, "texture_specular");
    }

    return Mesh(vertices, indices, textures);
}
