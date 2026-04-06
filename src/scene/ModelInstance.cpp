#include "scene/ModelInstance.h"

#include <glm/gtc/matrix_transform.hpp>

#include "core/ResourceManager.h"

#include "render/Texture.h"
#include "scene/Light.h"

ModelInstance::ModelInstance(const std::string& modelPath)
{
    model_ = std::make_unique<Model>(modelPath);
    shader_ = ResourceManager::getInstance().loadShader("model", "shaders/model.vert", "shaders/model.frag");
}

void ModelInstance::setTexture(const std::string& texturePath)
{
    diffuseTex_ = loadTextureFromFile(texturePath);
}

void ModelInstance::draw(const RenderContext& ctx) const
{
    shader_->use();

    // Transforms
    shader_->setMat4("model", modelMatrix());
    shader_->setMat4("view", ctx.view);
    shader_->setMat4("projection", ctx.projection);
    shader_->setVec3("viewPos", ctx.viewPos);

    // Default material (neutral white – texture overrides diffuse colour)
    shader_->setVec3("material.ambient", 1.0f, 1.0f, 1.0f);
    shader_->setVec3("material.diffuse", 1.0f, 1.0f, 1.0f);
    shader_->setVec3("material.specular", 0.5f, 0.5f, 0.5f);
    shader_->setFloat("material.shininess", 32.0f);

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
            p->applyToShader(*shader_, "pointLights[" + std::to_string(pointIdx) + "]");
            ++pointIdx;
        }
    }
    shader_->setInt("numPointLights", pointIdx);
    shader_->setFloat("bloomThreshold", ctx.bloomThreshold);

    if (diffuseTex_ != 0)
    {
        glActiveTexture(GL_TEXTURE0);
        shader_->setInt("texture_diffuse1", 0);
        glBindTexture(GL_TEXTURE_2D, diffuseTex_);
        shader_->setBool("hasTexture", true);
        model_->drawGeometryOnly();
        glActiveTexture(GL_TEXTURE0);
    }
    else
    {
        model_->draw(*shader_);
    }
}

void ModelInstance::drawDepth(const Shader& depthShader) const
{
    depthShader.setMat4("model", modelMatrix());
    model_->drawDepth(depthShader);
}
