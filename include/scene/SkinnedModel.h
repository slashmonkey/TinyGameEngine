#pragma once

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "render/EBO.h"
#include "render/Shader.h"
#include "render/Texture.h"
#include "render/VAO.h"
#include "render/VBO.h"
#include "scene/Drawable.h"

#define MAX_BONE_INFLUENCE 4
#define MAX_BONES 250

struct SkinnedVertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec3 Color;
    int boneIDs[MAX_BONE_INFLUENCE];
    float weights[MAX_BONE_INFLUENCE];
};

struct BoneInfo
{
    int id;
    glm::mat4 offset;
};

struct AssimpNodeData
{
    glm::mat4 transformation;
    std::string name;
    int childrenCount;
    std::vector<AssimpNodeData> children;
};

struct KeyPosition
{
    glm::vec3 position;
    float timeStamp;
};
struct KeyRotation
{
    glm::quat orientation;
    float timeStamp;
};
struct KeyScale
{
    glm::vec3 scale;
    float timeStamp;
};

class Bone
{
  private:
    std::vector<KeyPosition> positions_;
    std::vector<KeyRotation> rotations_;
    std::vector<KeyScale> scales_;
    int numPositions_;
    int numRotations_;
    int numScales_;

    glm::mat4 localTransform_;
    std::string name_;
    int id_;

  public:
    Bone(const std::string& name, int ID, const aiNodeAnim* channel);
    void update(float animationTime);
    glm::mat4 getLocalTransform() const
    {
        return localTransform_;
    }
    std::string getBoneName() const
    {
        return name_;
    }
    int getBoneID() const
    {
        return id_;
    }

  private:
    float getScaleFactor(float lastTimeStamp, float nextTimeStamp, float animationTime);
    glm::mat4 interpolatePosition(float animationTime);
    glm::mat4 interpolateRotation(float animationTime);
    glm::mat4 interpolateScaling(float animationTime);
};

class Animation
{
  public:
    Animation() = default;
    Animation(const aiScene* scene,
              const aiAnimation* animation,
              std::map<std::string, BoneInfo>& boneInfoMap,
              int& boneCount);
    Bone* findBone(const std::string& name);
    inline float getTicksPerSecond() const
    {
        return ticksPerSecond_;
    }
    inline float getDuration() const
    {
        return duration_;
    }
    inline const AssimpNodeData& getRootNode() const
    {
        return rootNode_;
    }
    inline const std::map<std::string, BoneInfo>& getBoneIDMap() const
    {
        return boneInfoMap_;
    }

  private:
    void readMissingBones(const aiAnimation* animation, std::map<std::string, BoneInfo>& boneInfoMap, int& boneCount);
    void readHierarchyData(AssimpNodeData& dest, const aiNode* src);

    float duration_;
    int ticksPerSecond_;
    std::vector<Bone> bones_;
    AssimpNodeData rootNode_;
    std::map<std::string, BoneInfo> boneInfoMap_;
};

class Animator
{
  public:
    Animator(Animation* animation);
    void updateAnimation(float dt);
    void playAnimation(Animation* pAnimation);
    void calculateBoneTransform(const AssimpNodeData* node, glm::mat4 parentTransform);
    const std::vector<glm::mat4>& getFinalBoneMatrices() const
    {
        return finalBoneMatrices_;
    }

  private:
    std::vector<glm::mat4> finalBoneMatrices_;
    Animation* currentAnimation_;
    float currentTime_;
    float deltaTime_;
};

class SkinnedMesh
{
  public:
    VAO vao;
    VBO vbo;
    std::unique_ptr<EBO> ebo;
    std::vector<Texture> textures;
    int vertexCount;
    int indexCount;

    SkinnedMesh(std::vector<SkinnedVertex>& vertices,
                std::vector<unsigned int>& indices,
                std::vector<Texture>& textures);
    void draw(const Shader& shader) const;
};

class SkinnedModel : public Drawable
{
  public:
    SkinnedModel(const std::string& path);
    void setTexture(const std::string& path);
    void update(float dt) override;
    void draw(const RenderContext& ctx) const override;
    void drawDepth(const Shader& depthShader) const override;

  private:
    std::vector<SkinnedMesh> meshes_;
    std::string directory_;
    std::map<std::string, BoneInfo> boneInfoMap_;
    int boneCounter_ = 0;
    std::shared_ptr<Shader> shader_;
    unsigned int diffuseTex_ = 0;

    std::unique_ptr<Animation> animation_;
    std::unique_ptr<Animator> animator_;

    void loadModel(const std::string& path);
    void processNode(aiNode* node, const aiScene* scene);
    SkinnedMesh processMesh(aiMesh* mesh, const aiScene* scene);
    void setVertexBoneDataToDefault(SkinnedVertex& vertex);
    void setVertexBoneData(SkinnedVertex& vertex, int boneID, float weight);
    void extractBoneWeightForVertices(std::vector<SkinnedVertex>& vertices, aiMesh* mesh, const aiScene* scene);
};
