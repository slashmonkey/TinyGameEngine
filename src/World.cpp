#include "World.h"

#include <algorithm>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Cube.h"
#include "Grid.h"
#include "Light.h"
#include "LitCube.h"
#include "ModelInstance.h"

World::World(Window& window) : window(window), camera(glm::vec3(0.0f, 1.5f, 5.0f)), input(camera, 1280.0f, 720.0f) {
  // Wire up window events to input handler
  window.setEventCallback([this](Event& e) { input.onEvent(e); });
}

// ── Object management ────────────────────────────────────────────
void World::addObject(std::shared_ptr<Drawable> obj) { objects.push_back(std::move(obj)); }

void World::removeObject(const std::shared_ptr<Drawable>& obj) {
  objects.erase(std::remove(objects.begin(), objects.end(), obj), objects.end());
}

// ── Light management ─────────────────────────────────────────────
void World::addLight(std::shared_ptr<Light> light) { lights.push_back(std::move(light)); }

void World::removeLight(const std::shared_ptr<Light>& light) {
  lights.erase(std::remove(lights.begin(), lights.end(), light), lights.end());
}

void World::loadDemoScene() {
  addObject(std::make_shared<Grid>());

  // 1. Unlit cube (left)
  auto unlitCube = std::make_shared<Cube>();
  unlitCube->position = glm::vec3(-2.0f, 0.6f, 0.0f);
  addObject(unlitCube);

  // 2. Gold lit cube (center)
  auto goldCube = std::make_shared<LitCube>();
  goldCube->position = glm::vec3(0.0f, 0.6f, 0.0f);
  goldCube->setMaterial(std::make_shared<Material>(glm::vec3(0.24725f, 0.1995f, 0.0745f), glm::vec3(0.75164f, 0.60648f, 0.22648f),
                                                   glm::vec3(0.628281f, 0.555802f, 0.366065f), 51.2f));
  addObject(goldCube);

  // 3. Chrome lit cube (right)
  auto chromeCube = std::make_shared<LitCube>();
  chromeCube->position = glm::vec3(2.0f, 0.6f, 0.0f);
  chromeCube->setMaterial(std::make_shared<Material>(glm::vec3(0.25f, 0.25f, 0.25f), glm::vec3(0.4f, 0.4f, 0.4f),
                                                     glm::vec3(0.774597f, 0.774597f, 0.774597f), 76.8f));
  addObject(chromeCube);

  addLight(std::make_shared<DirectionalLight>(glm::vec3(-0.2f, -1.0f, -0.3f), // direction
                                              glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                                              glm::vec3(0.4f, 0.4f, 0.4f),    // diffuse
                                              glm::vec3(0.5f, 0.5f, 0.5f)     // specular
                                              ));

  addLight(std::make_shared<PointLight>(glm::vec3(1.2f, 1.0f, 2.0f),    // position
                                        glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                                        glm::vec3(0.8f, 0.8f, 0.8f),    // diffuse
                                        glm::vec3(1.0f, 1.0f, 1.0f)     // specular
                                        ));

  // ── Mannequin (FBX with texture) ────────────────────────────────
  auto mannequin =
      std::make_shared<ModelInstance>("assets/KayKit_Character_Animations/Mannequin Character/characters/Mannequin_Medium.fbx");
  mannequin->position = glm::vec3(4.0f, 0.0f, 0.0f); // right of the cubes
  mannequin->scale = glm::vec3(1.0f);                // FBX is already in metres
  addObject(mannequin);
}

// ── Per-frame update (input, animation logic) ────────────────────
void World::update(float dt) {
  input.processKeyboard(window.getGLFWWindow(), dt);
  for (auto& obj : objects) {
    obj->update(dt);
  }
}

// ── Render ───────────────────────────────────────────────────────
void World::render() {
  glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::mat4 view = camera.getViewMatrix();

  int width, height;
  window.getFramebufferSize(width, height);
  float aspect = static_cast<float>(width) / static_cast<float>(height);
  glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);

  RenderContext ctx{view, projection, camera.Position, lights};
  for (const auto& obj : objects) {
    obj->draw(ctx);
  }
}
