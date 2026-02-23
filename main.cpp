#include "Window.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Camera.h"
#include "Cube.h"
#include "Grid.h"
#include "Input.h"
#include "Shader.h"

constexpr unsigned int SCR_WIDTH = 1280;
constexpr unsigned int SCR_HEIGHT = 720;

int main() {
  Window window(SCR_WIDTH, SCR_HEIGHT, "TinyGameEngine");
  if (!window.init()) {
    return -1;
  }

  glEnable(GL_DEPTH_TEST);

  Camera camera(glm::vec3(0.0f, 1.5f, 5.0f));
  Input input(camera, static_cast<float>(SCR_WIDTH),
              static_cast<float>(SCR_HEIGHT));
  input.registerCallbacks(window.getGLFWWindow());

  Shader shader("shaders/default.vert", "shaders/default.frag");

  Cube cube;
  Grid grid;

  float lastFrame = 0.0f;

  while (!window.shouldClose()) {
    auto currentFrame = static_cast<float>(glfwGetTime());
    float deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    input.processKeyboard(window.getGLFWWindow(), deltaTime);

    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();

    glm::mat4 view = camera.getViewMatrix();
    shader.setMat4("view", view);

    int width, height;
    window.getFramebufferSize(width, height);
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection =
        glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);
    shader.setMat4("projection", projection);

    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    grid.draw();

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.6f, 0.0f));
    model = glm::rotate(model, currentFrame, glm::vec3(0.0f, 1.0f, 0.0f));
    model =
        glm::rotate(model, currentFrame * 0.4f, glm::vec3(1.0f, 0.0f, 0.0f));
    shader.setMat4("model", model);
    cube.draw();

    window.swapBuffers();
    window.pollEvents();
  }

  return 0;
}
