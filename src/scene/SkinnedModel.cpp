#include "scene/SkinnedModel.h"

#include <assimp/postprocess.h>
#include <cassert>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "core/ResourceManager.h"

#include "scene/Light.h"

// ── Helpers ──────────────────────────────────────────────────────────
static glm::mat4 convertMatrixToGLMFormat(const aiMatrix4x4& from)
{
    glm::mat4 to;
    // Col 0
    to[0][0] = from.a1;
    to[0][1] = from.b1;
    to[0][2] = from.c1;
    to[0][3] = from.d1;
    // Col 1
    to[1][0] = from.a2;
    to[1][1] = from.b2;
    to[1][2] = from.c2;
    to[1][3] = from.d2;
    // Col 2
    to[2][0] = from.a3;
    to[2][1] = from.b3;
    to[2][2] = from.c3;
    to[2][3] = from.d3;
    // Col 3
    to[3][0] = from.a4;
    to[3][1] = from.b4;
    to[3][2] = from.c4;
    to[3][3] = from.d4;
    return to;
}
static glm::vec3 getGLMVec(const aiVector3D& vec)
{
    return glm::vec3(vec.x, vec.y, vec.z);
}
static glm::quat getGLMQuat(const aiQuaternion& pOrientation)
{
    return glm::quat(pOrientation.w, pOrientation.x, pOrientation.y, pOrientation.z);
}
static std::string resolveTexturePath(const std::string& rawPath, const std::string& modelDir)
{
    return rawPath;
}

// ── Bone ──────────────────────────────────────────────────────────────
Bone::Bone(const std::string& name, int ID, const aiNodeAnim* channel)
    : name_(name)
    , id_(ID)
    , localTransform_(1.0f)
{
    numPositions_ = channel->mNumPositionKeys;
    for (int positionIndex = 0; positionIndex < numPositions_; ++positionIndex)
    {
        KeyPosition data;
        data.position = getGLMVec(channel->mPositionKeys[positionIndex].mValue);
        data.timeStamp = channel->mPositionKeys[positionIndex].mTime;
        positions_.push_back(data);
    }
    numRotations_ = channel->mNumRotationKeys;
    for (int rotationIndex = 0; rotationIndex < numRotations_; ++rotationIndex)
    {
        KeyRotation data;
        data.orientation = getGLMQuat(channel->mRotationKeys[rotationIndex].mValue);
        data.timeStamp = channel->mRotationKeys[rotationIndex].mTime;
        rotations_.push_back(data);
    }
    numScales_ = channel->mNumScalingKeys;
    for (int keyIndex = 0; keyIndex < numScales_; ++keyIndex)
    {
        KeyScale data;
        data.scale = getGLMVec(channel->mScalingKeys[keyIndex].mValue);
        data.timeStamp = channel->mScalingKeys[keyIndex].mTime;
        scales_.push_back(data);
    }
}
void Bone::update(float animationTime)
{
    glm::mat4 translation = interpolatePosition(animationTime);
    glm::mat4 rotation = interpolateRotation(animationTime);
    glm::mat4 scale = interpolateScaling(animationTime);
    localTransform_ = translation * rotation * scale;
}
float Bone::getScaleFactor(float lastTimeStamp, float nextTimeStamp, float animationTime)
{
    return (animationTime - lastTimeStamp) / (nextTimeStamp - lastTimeStamp);
}
glm::mat4 Bone::interpolatePosition(float animationTime)
{
    if (numPositions_ == 1)
        return glm::translate(glm::mat4(1.0f), positions_[0].position);
    int p0Index = 0, p1Index = 1;
    for (int i = 0; i < numPositions_ - 1; ++i)
    {
        if (animationTime < positions_[i + 1].timeStamp)
        {
            p0Index = i;
            p1Index = i + 1;
            break;
        }
    }
    float scaleFactor = getScaleFactor(positions_[p0Index].timeStamp, positions_[p1Index].timeStamp, animationTime);
    glm::vec3 finalPosition = glm::mix(positions_[p0Index].position, positions_[p1Index].position, scaleFactor);
    return glm::translate(glm::mat4(1.0f), finalPosition);
}
glm::mat4 Bone::interpolateRotation(float animationTime)
{
    if (numRotations_ == 1)
    {
        auto rotation = glm::normalize(rotations_[0].orientation);
        return glm::mat4_cast(rotation);
    }
    int p0Index = 0, p1Index = 1;
    for (int i = 0; i < numRotations_ - 1; ++i)
    {
        if (animationTime < rotations_[i + 1].timeStamp)
        {
            p0Index = i;
            p1Index = i + 1;
            break;
        }
    }
    float scaleFactor = getScaleFactor(rotations_[p0Index].timeStamp, rotations_[p1Index].timeStamp, animationTime);
    glm::quat finalRotation = glm::slerp(rotations_[p0Index].orientation, rotations_[p1Index].orientation, scaleFactor);
    return glm::mat4_cast(glm::normalize(finalRotation));
}
glm::mat4 Bone::interpolateScaling(float animationTime)
{
    if (numScales_ == 1)
        return glm::scale(glm::mat4(1.0f), scales_[0].scale);
    int p0Index = 0, p1Index = 1;
    for (int i = 0; i < numScales_ - 1; ++i)
    {
        if (animationTime < scales_[i + 1].timeStamp)
        {
            p0Index = i;
            p1Index = i + 1;
            break;
        }
    }
    float scaleFactor = getScaleFactor(scales_[p0Index].timeStamp, scales_[p1Index].timeStamp, animationTime);
    glm::vec3 finalScale = glm::mix(scales_[p0Index].scale, scales_[p1Index].scale, scaleFactor);
    return glm::scale(glm::mat4(1.0f), finalScale);
}

// ── Animation ──────────────────────────────────────────────────────────
Animation::Animation(const aiScene* scene,
                     const aiAnimation* anim,
                     std::map<std::string, BoneInfo>& boneInfoMap,
                     int& boneCount)
    : boneInfoMap_(boneInfoMap)
{
    duration_ = anim->mDuration;
    ticksPerSecond_ = anim->mTicksPerSecond != 0 ? anim->mTicksPerSecond : 25.0f;
    readHierarchyData(rootNode_, scene->mRootNode);
    readMissingBones(anim, boneInfoMap_, boneCount);
    boneInfoMap = boneInfoMap_;
}
Bone* Animation::findBone(const std::string& name)
{
    for (auto& bone : bones_)
        if (bone.getBoneName() == name)
            return &bone;
    return nullptr;
}
void Animation::readMissingBones(const aiAnimation* animation,
                                 std::map<std::string, BoneInfo>& boneInfoMap,
                                 int& boneCount)
{
    for (int i = 0; i < animation->mNumChannels; i++)
    {
        auto channel = animation->mChannels[i];
        std::string boneName = channel->mNodeName.data;
        if (boneInfoMap.find(boneName) == boneInfoMap.end())
        {
            BoneInfo newBoneInfo;
            newBoneInfo.id = boneCount;
            newBoneInfo.offset = glm::mat4(1.0f);
            boneInfoMap[boneName] = newBoneInfo;
            boneCount++;
        }
        bones_.push_back(Bone(boneName, boneInfoMap[boneName].id, channel));
    }
}
void Animation::readHierarchyData(AssimpNodeData& dest, const aiNode* src)
{
    dest.name = src->mName.data;
    dest.transformation = convertMatrixToGLMFormat(src->mTransformation);
    dest.childrenCount = src->mNumChildren;
    for (int i = 0; i < src->mNumChildren; i++)
    {
        AssimpNodeData newData;
        readHierarchyData(newData, src->mChildren[i]);
        dest.children.push_back(newData);
    }
}

// ── Animator ──────────────────────────────────────────────────────────
Animator::Animator(Animation* animation)
{
    currentTime_ = 0.0;
    currentAnimation_ = animation;
    finalBoneMatrices_.reserve(MAX_BONES);
    for (int i = 0; i < MAX_BONES; i++)
        finalBoneMatrices_.push_back(glm::mat4(1.0f));
}
void Animator::updateAnimation(float dt)
{
    deltaTime_ = dt;
    if (currentAnimation_)
    {
        currentTime_ += currentAnimation_->getTicksPerSecond() * dt;
        currentTime_ = fmod(currentTime_, currentAnimation_->getDuration());
        calculateBoneTransform(&currentAnimation_->getRootNode(), glm::mat4(1.0f));
    }
}
void Animator::playAnimation(Animation* pAnimation)
{
    currentAnimation_ = pAnimation;
    currentTime_ = 0.0f;
}
void Animator::calculateBoneTransform(const AssimpNodeData* node, glm::mat4 parentTransform)
{
    std::string nodeName = node->name;
    glm::mat4 nodeTransform = node->transformation;
    Bone* Bone = currentAnimation_->findBone(nodeName);
    if (Bone)
    {
        Bone->update(currentTime_);
        nodeTransform = Bone->getLocalTransform();
    }
    glm::mat4 globalTransformation = parentTransform * nodeTransform;
    auto boneInfoMap = currentAnimation_->getBoneIDMap();
    if (boneInfoMap.find(nodeName) != boneInfoMap.end())
    {
        int index = boneInfoMap[nodeName].id;
        glm::mat4 offset = boneInfoMap[nodeName].offset;
        finalBoneMatrices_[index] = globalTransformation * offset;
    }
    for (int i = 0; i < node->childrenCount; i++)
        calculateBoneTransform(&node->children[i], globalTransformation);
}

// ── SkinnedMesh ──────────────────────────────────────────────────────────
SkinnedMesh::SkinnedMesh(std::vector<SkinnedVertex>& vertices,
                         std::vector<unsigned int>& indices,
                         std::vector<Texture>& textures_)
    : vbo(vertices.data(), vertices.size() * sizeof(SkinnedVertex))
    , textures(textures_)
{
    vertexCount = static_cast<int>(vertices.size());
    indexCount = static_cast<int>(indices.size());
    vao.bind();
    vbo.bind();
    if (!indices.empty())
        ebo = std::make_unique<EBO>(indices.data(), indices.size() * sizeof(unsigned int));

    vao.linkAttrib(vbo, 0, 3, GL_FLOAT, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, Position));
    vao.linkAttrib(vbo, 1, 3, GL_FLOAT, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, Normal));
    vao.linkAttrib(vbo, 2, 2, GL_FLOAT, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, TexCoords));
    vao.linkAttrib(vbo, 3, 3, GL_FLOAT, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, Color));
    glEnableVertexAttribArray(4);
    glVertexAttribIPointer(4, 4, GL_INT, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, boneIDs));
    glEnableVertexAttribArray(5);
    glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*) offsetof(SkinnedVertex, weights));
    vao.unbind();
}
void SkinnedMesh::draw(const Shader& shader) const
{
    unsigned int diffNr = 0, specNr = 0;
    for (unsigned int i = 0; i < textures.size(); i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        std::string uniformName;
        if (textures[i].type == "texture_diffuse")
            uniformName = "texture_diffuse" + std::to_string(++diffNr);
        else if (textures[i].type == "texture_specular")
            uniformName = "texture_specular" + std::to_string(++specNr);
        else
            uniformName = textures[i].type;
        shader.setInt(uniformName.c_str(), static_cast<int>(i));
        glBindTexture(GL_TEXTURE_2D, textures[i].id);
    }
    shader.setBool("hasTexture", !textures.empty());
    vao.bind();
    if (ebo)
    {
        ebo->bind();
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    }
    else
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }
    glActiveTexture(GL_TEXTURE0);
}

// ── SkinnedModel ─────────────────────────────────────────────────────────
SkinnedModel::SkinnedModel(const std::string& path)
{
    loadModel(path);
    shader_ =
        ResourceManager::getInstance().loadShader("skinned_model", "shaders/skinned_model.vert", "shaders/model.frag");
}
void SkinnedModel::setTexture(const std::string& path)
{
    diffuseTex_ = loadTextureFromFile(path);
}
void SkinnedModel::update(float dt)
{
    if (animator_)
        animator_->updateAnimation(dt);
}
void SkinnedModel::draw(const RenderContext& ctx) const
{
    shader_->use();
    shader_->setMat4("model", modelMatrix());
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);
    shader_->setVec3("material.ambient", 1.0f, 1.0f, 1.0f);
    shader_->setVec3("material.diffuse", 1.0f, 1.0f, 1.0f);
    shader_->setVec3("material.specular", 0.5f, 0.5f, 0.5f);
    shader_->setFloat("material.shininess", 32.0f);
    shader_->setMat4("lightSpaceMatrix", ctx.lightSpaceMatrix);
    shader_->setInt("shadowMap", ctx.shadowMapUnit);
    shader_->setFloat("lightSize", ctx.lightSize);
    shader_->setInt("usePCSS", ctx.usePCSS ? 1 : 0);

    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
            d->applyToShader(*shader_, "dirLight");
        else if (auto* p = dynamic_cast<PointLight*>(light.get()))
        {
            p->applyToShader(*shader_, "pointLights[" + std::to_string(pointIdx) + "]");
            ++pointIdx;
        }
    }
    shader_->setInt("numPointLights", pointIdx);
    shader_->setFloat("bloomThreshold", ctx.bloomThreshold);

    if (animator_)
    {
        auto transforms = animator_->getFinalBoneMatrices();
        for (int i = 0; i < transforms.size(); ++i)
            shader_->setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);
    }

    if (diffuseTex_ != 0)
    {
        glActiveTexture(GL_TEXTURE0);
        shader_->setInt("texture_diffuse1", 0);
        glBindTexture(GL_TEXTURE_2D, diffuseTex_);
        shader_->setBool("hasTexture", true);
        for (const auto& mesh : meshes_)
        {
            mesh.vao.bind();
            if (mesh.ebo)
                glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
            else
                glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
        }
        glActiveTexture(GL_TEXTURE0);
    }
    else
    {
        for (const auto& mesh : meshes_)
            mesh.draw(*shader_);
    }
}
void SkinnedModel::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    depthShader.setInt("isSkinned", 1);
    if (animator_)
    {
        auto transforms = animator_->getFinalBoneMatrices();
        for (int i = 0; i < transforms.size(); ++i)
            depthShader.setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);
    }
    for (const auto& mesh : meshes_)
    {
        mesh.vao.bind();
        if (mesh.ebo)
            glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
        else
            glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    }
    depthShader.setInt("isSkinned", 0);
}

void SkinnedModel::setVertexBoneDataToDefault(SkinnedVertex& vertex)
{
    for (int i = 0; i < MAX_BONE_INFLUENCE; i++)
    {
        vertex.boneIDs[i] = -1;
        vertex.weights[i] = 0.0f;
    }
}
void SkinnedModel::setVertexBoneData(SkinnedVertex& vertex, int boneID, float weight)
{
    if (weight <= 0.0f)
        return;
    int minIndex = -1;
    float minWeight = weight;
    for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
    {
        if (vertex.boneIDs[i] < 0)
        {
            vertex.weights[i] = weight;
            vertex.boneIDs[i] = boneID;
            return;
        }
        if (vertex.weights[i] < minWeight)
        {
            minIndex = i;
            minWeight = vertex.weights[i];
        }
    }
    // If all spots are taken and we found a smaller weight to evict
    if (minIndex != -1)
    {
        vertex.weights[minIndex] = weight;
        vertex.boneIDs[minIndex] = boneID;
    }
}
void SkinnedModel::extractBoneWeightForVertices(std::vector<SkinnedVertex>& vertices,
                                                aiMesh* mesh,
                                                const aiScene* scene)
{
    for (int boneIndex = 0; boneIndex < mesh->mNumBones; ++boneIndex)
    {
        int boneID = -1;
        std::string boneName = mesh->mBones[boneIndex]->mName.C_Str();
        if (boneInfoMap_.find(boneName) == boneInfoMap_.end())
        {
            BoneInfo newBoneInfo;
            newBoneInfo.id = boneCounter_;
            newBoneInfo.offset = convertMatrixToGLMFormat(mesh->mBones[boneIndex]->mOffsetMatrix);
            boneInfoMap_[boneName] = newBoneInfo;
            boneID = boneCounter_;
            boneCounter_++;
        }
        else
        {
            boneID = boneInfoMap_[boneName].id;
        }
        assert(boneID != -1);
        auto weights = mesh->mBones[boneIndex]->mWeights;
        int numWeights = mesh->mBones[boneIndex]->mNumWeights;
        for (int weightIndex = 0; weightIndex < numWeights; ++weightIndex)
        {
            int vertexId = weights[weightIndex].mVertexId;
            float weight = weights[weightIndex].mWeight;
            assert(vertexId <= vertices.size());
            setVertexBoneData(vertices[vertexId], boneID, weight);
        }
    }
}

void SkinnedModel::loadModel(const std::string& path)
{
    Assimp::Importer importer;
    unsigned int flags = aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals;
    const aiScene* scene = importer.ReadFile(path, flags);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cerr << "[SkinnedModel] Assimp error: " << importer.GetErrorString() << "\n";
        return;
    }
    directory_ = path.substr(0, path.find_last_of('/'));
    processNode(scene->mRootNode, scene);

    if (scene->mNumAnimations > 0)
    {
        animation_ = std::make_unique<Animation>(scene, scene->mAnimations[0], boneInfoMap_, boneCounter_);
        animator_ = std::make_unique<Animator>(animation_.get());
    }
}

void SkinnedModel::processNode(aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
        meshes_.push_back(processMesh(scene->mMeshes[node->mMeshes[i]], scene));
    for (unsigned int i = 0; i < node->mNumChildren; i++)
        processNode(node->mChildren[i], scene);
}

SkinnedMesh SkinnedModel::processMesh(aiMesh* mesh, const aiScene* scene)
{
    std::vector<SkinnedVertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        SkinnedVertex v;
        setVertexBoneDataToDefault(v);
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
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        const aiFace& face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }
    extractBoneWeightForVertices(vertices, mesh, scene);
    return SkinnedMesh(vertices, indices, textures);
}
