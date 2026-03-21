#include "PBRModelInstance.h"

#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <filesystem>

#include "Light.h"
#include "ResourceManager.h"
#include "Texture.h"

PBRModelInstance::PBRModelInstance(const std::string& modelPath, const std::string& textureDir)
{
    model_ = std::make_unique<Model>(modelPath);
    shader_ = ResourceManager::getInstance().loadShader("pbr_model", "shaders/pbr_model.vert", "shaders/pbr_model.frag");

    // Load PBR maps
    albedoMap_ = loadTexture(textureDir + "/Shiba_Base_Color.png");
    normalMap_ = loadTexture(textureDir + "/Shiba_Normal_OpenGL.png");
    metallicMap_ = loadTexture(textureDir + "/Shiba_Metallic.png");
    roughnessMap_ = loadTexture(textureDir + "/Shiba_Roughness.png");
    aoMap_ = loadTexture(textureDir + "/Shiba_Mixed_AO.png");
    emissiveMap_ = loadTexture(textureDir + "/Shiba_Emissive.png");
}

unsigned int PBRModelInstance::loadTexture(const std::string& path) const
{
    if (!std::filesystem::exists(path)) {
        std::cerr << "Warning: PBR map not found: " << path << "\n";
        return 0; // return dummy texture id or 0
    }
    return loadTextureFromFile(path);
}

void PBRModelInstance::draw(const RenderContext& ctx) const
{
    shader_->use();

    // Transforms
    shader_->setMat4("model", modelMatrix());
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);
    
    // Bind maps
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, albedoMap_);
    shader_->setInt("albedoMap", 0);
    
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, normalMap_);
    shader_->setInt("normalMap", 1);
    
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, metallicMap_);
    shader_->setInt("metallicMap", 2);
    
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, roughnessMap_);
    shader_->setInt("roughnessMap", 3);
    
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_2D, aoMap_);
    shader_->setInt("aoMap", 4);
    
    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_2D, emissiveMap_);
    shader_->setInt("emissiveMap", 5);

    // Shadow map – use unit 8 so it never collides with mesh textures (0-7)
    shader_->setMat4("lightSpaceMatrix", ctx.lightSpaceMatrix);
    shader_->setInt("shadowMap", ctx.shadowMapUnit);
    shader_->setFloat("lightSize", ctx.lightSize);
    shader_->setInt("usePCSS", ctx.usePCSS ? 1 : 0);

    // Lights
    int pointIdx = 0;
    for (const auto& light : ctx.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
            d->applyToShader(*shader_, "dirLight");
        else if (auto* p = dynamic_cast<PointLight*>(light.get()))
        {
            if (pointIdx < MAX_POINT_LIGHTS) { // from Light.h
                p->applyToShader(*shader_, "pointLights[" + std::to_string(pointIdx) + "]");
                ++pointIdx;
            }
        }
    }
    shader_->setInt("numPointLights", pointIdx);
    shader_->setFloat("bloomThreshold", ctx.bloomThreshold);

    model_->draw(*shader_);
    
    glActiveTexture(GL_TEXTURE0);
}

void PBRModelInstance::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    model_->drawDepth(depthShader);
}
