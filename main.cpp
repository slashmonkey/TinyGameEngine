#include "Window.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Camera.h"
#include "Cube.h"
#include "Grid.h"
#include "Input.h"
#include "Light.h"
#include "LitCube.h"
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
  Input input(camera, static_cast<float>(SCR_WIDTH), static_cast<float>(SCR_HEIGHT));

  window.setEventCallback([&input](Event& e) { input.onEvent(e); });

  Shader shader("shaders/default.vert", "shaders/default.frag");
  Shader litShader("shaders/lit.vert", "shaders/lit.frag");

  Cube cube;
  LitCube litCube;
  Grid grid;

  DirectionalLight dirLight(glm::vec3(-0.2f, -1.0f, -0.3f), // direction
                            glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                            glm::vec3(0.4f, 0.4f, 0.4f),    // diffuse
                            glm::vec3(0.5f, 0.5f, 0.5f)     // specular
  );

  PointLight pointLight(glm::vec3(1.2f, 1.0f, 2.0f),    // position
                        glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                        glm::vec3(0.8f, 0.8f, 0.8f),    // diffuse
                        glm::vec3(1.0f, 1.0f, 1.0f)     // specular
  );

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
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);
    shader.setMat4("projection", projection);

    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    grid.draw();

    // unlit cube
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-1.0f, 0.6f, 0.0f));
    model = glm::rotate(model, currentFrame, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, currentFrame * 0.4f, glm::vec3(1.0f, 0.0f, 0.0f));
    shader.setMat4("model", model);
    cube.draw();

    // lit cube
    litShader.use();

    dirLight.applyToShader(litShader, "dirLight");
    pointLight.applyToShader(litShader, "pointLight");

    litShader.setVec3("viewPos", camera.Position);

    litShader.setMat4("view", view);
    litShader.setMat4("projection", projection);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(1.0f, 0.6f, 0.0f));
    model = glm::rotate(model, currentFrame, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, currentFrame * 0.4f, glm::vec3(1.0f, 0.0f, 0.0f));
    litShader.setMat4("model", model);
    litCube.draw();

    window.swapBuffers();
    window.pollEvents();
  }

  return 0;
}
