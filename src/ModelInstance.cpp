#include "ModelInstance.h"
#include "Light.h"
#include "Material.h"
#include "ResourceManager.h"
#include <glm/gtc/matrix_transform.hpp>

ModelInstance::ModelInstance(const std::string& modelPath) {
  model = std::make_unique<Model>(modelPath);
  shader = ResourceManager::getInstance().loadShader("model", "shaders/model.vert", "shaders/model.frag");
}

void ModelInstance::draw(const RenderContext& ctx) const {
  shader->use();

  // Transforms
  shader->setMat4("model", modelMatrix());
  shader->setMat4("view", ctx.view);
  shader->setMat4("projection", ctx.projection);
  shader->setVec3("viewPos", ctx.viewPos);

  // Default material (neutral white – texture overrides diffuse colour)
  shader->setVec3("material.ambient", 1.0f, 1.0f, 1.0f);
  shader->setVec3("material.diffuse", 1.0f, 1.0f, 1.0f);
  shader->setVec3("material.specular", 0.5f, 0.5f, 0.5f);
  shader->setFloat("material.shininess", 32.0f);

  // Lights
  for (const auto& light : ctx.lights) {
    if (auto* d = dynamic_cast<DirectionalLight*>(light.get()))
      d->applyToShader(*shader, "dirLight");
    else if (auto* p = dynamic_cast<PointLight*>(light.get()))
      p->applyToShader(*shader, "pointLight");
  }

  model->draw(*shader);
}
