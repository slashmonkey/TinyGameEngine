#include "World.h"

#include <algorithm>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Cube.h"
#include "Grid.h"
#include "Light.h"
#include "LitCube.h"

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

  auto unlitCube = std::make_shared<Cube>();
  unlitCube->position = glm::vec3(-1.0f, 0.6f, 0.0f);
  addObject(unlitCube);

  auto litCube = std::make_shared<LitCube>();
  litCube->position = glm::vec3(1.0f, 0.6f, 0.0f);
  addObject(litCube);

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
