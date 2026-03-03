#include "Window.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Camera.h"
#include "Cube.h"
#include "Grid.h"
#include "Input.h"
#include "Light.h"
#include "LitCube.h"
#include "World.h"

constexpr unsigned int SCR_WIDTH = 1280;
constexpr unsigned int SCR_HEIGHT = 720;

int main() {
  Window window(SCR_WIDTH, SCR_HEIGHT, "TinyGameEngine");
  if (!window.init()) {
    return -1;
  }

  glEnable(GL_DEPTH_TEST);

  Camera camera(glm::vec3(0.0f, 1.5f, 5.0f));
  Input input(camera, static_cast<float>(SCR_WIDTH), static_cast<float>(SCR_HEIGHT));

  window.setEventCallback([&input](Event& e) { input.onEvent(e); });

  // ── Build the world ──────────────────────────────────────────────
  World world;

  // Grid
  world.addObject(std::make_shared<Grid>());

  // Unlit cube (left)
  auto unlitCube = std::make_shared<Cube>();
  unlitCube->position = glm::vec3(-1.0f, 0.6f, 0.0f);
  world.addObject(unlitCube);

  // Lit cube (right)
  auto litCube = std::make_shared<LitCube>();
  litCube->position = glm::vec3(1.0f, 0.6f, 0.0f);
  world.addObject(litCube);

  // Directional light (sun)
  world.addLight(std::make_shared<DirectionalLight>(glm::vec3(-0.2f, -1.0f, -0.3f), // direction
                                                    glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                                                    glm::vec3(0.4f, 0.4f, 0.4f),    // diffuse
                                                    glm::vec3(0.5f, 0.5f, 0.5f)     // specular
                                                    ));

  // Point light
  world.addLight(std::make_shared<PointLight>(glm::vec3(1.2f, 1.0f, 2.0f),    // position
                                              glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                                              glm::vec3(0.8f, 0.8f, 0.8f),    // diffuse
                                              glm::vec3(1.0f, 1.0f, 1.0f)     // specular
                                              ));

  float lastFrame = 0.0f;

  while (!window.shouldClose()) {
    auto currentFrame = static_cast<float>(glfwGetTime());
    float deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    input.processKeyboard(window.getGLFWWindow(), deltaTime);

    // Spin the cubes via their rotation property
    unlitCube->rotation.y = currentFrame;
    unlitCube->rotation.x = currentFrame * 0.4f;
    litCube->rotation.y = currentFrame;
    litCube->rotation.x = currentFrame * 0.4f;

    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 view = camera.getViewMatrix();

    int width, height;
    window.getFramebufferSize(width, height);
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);

    world.draw(view, projection, camera.Position);

    window.swapBuffers();
    window.pollEvents();
  }

  return 0;
}
