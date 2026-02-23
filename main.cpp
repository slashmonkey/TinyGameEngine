#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Camera.h"
#include "Shader.h"

#include <iostream>

// ═══════════════════════════════════════════════════════════════
// Settings
// ═══════════════════════════════════════════════════════════════
constexpr unsigned int SCR_WIDTH = 1280;
constexpr unsigned int SCR_HEIGHT = 720;

// ═══════════════════════════════════════════════════════════════
// Global state
// ═══════════════════════════════════════════════════════════════
Camera camera(glm::vec3(0.0f, 1.5f, 5.0f));

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ═══════════════════════════════════════════════════════════════
// Callbacks
// ═══════════════════════════════════════════════════════════════
void framebufferSizeCallback(GLFWwindow * /*window*/, int width, int height) {
  glViewport(0, 0, width, height);
}

void mouseCallback(GLFWwindow * /*window*/, double xposIn, double yposIn) {
  auto xpos = static_cast<float>(xposIn);
  auto ypos = static_cast<float>(yposIn);

  if (firstMouse) {
    lastX = xpos;
    lastY = ypos;
    firstMouse = false;
  }

  float xOffset = xpos - lastX;
  float yOffset = lastY - ypos; // reversed: y goes bottom → top
  lastX = xpos;
  lastY = ypos;

  camera.processMouseMovement(xOffset, yOffset);
}

void scrollCallback(GLFWwindow * /*window*/, double /*xoffset*/,
                    double yoffset) {
  camera.processMouseScroll(static_cast<float>(yoffset));
}

// ═══════════════════════════════════════════════════════════════
// Input
// ═══════════════════════════════════════════════════════════════
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    camera.processKeyboard(FORWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    camera.processKeyboard(BACKWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    camera.processKeyboard(LEFT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    camera.processKeyboard(RIGHT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
    camera.processKeyboard(UP, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    camera.processKeyboard(DOWN, deltaTime);
}

// ═══════════════════════════════════════════════════════════════
// Main
// ═══════════════════════════════════════════════════════════════
int main() {
  // ── GLFW init ───────────────────────────────────────────────
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "TinyGameEngine",
                                        nullptr, nullptr);
  if (!window) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
  glfwSetCursorPosCallback(window, mouseCallback);
  glfwSetScrollCallback(window, scrollCallback);
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  // ── GLAD init ───────────────────────────────────────────────
  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::cerr << "Failed to initialise GLAD\n";
    return -1;
  }

  // ── OpenGL state ────────────────────────────────────────────
  glEnable(GL_DEPTH_TEST);

  // ── Shader ──────────────────────────────────────────────────
  Shader shader("shaders/default.vert", "shaders/default.frag");

  // ── Cube vertex data (position + color) ─────────────────────
  // clang-format off
    float vertices[] = {
        // positions          // colors
        // Front face (red-ish)
        -0.5f, -0.5f,  0.5f,  0.90f, 0.30f, 0.35f,
         0.5f, -0.5f,  0.5f,  0.95f, 0.35f, 0.30f,
         0.5f,  0.5f,  0.5f,  1.00f, 0.40f, 0.35f,
         0.5f,  0.5f,  0.5f,  1.00f, 0.40f, 0.35f,
        -0.5f,  0.5f,  0.5f,  0.85f, 0.30f, 0.40f,
        -0.5f, -0.5f,  0.5f,  0.90f, 0.30f, 0.35f,

        // Back face (blue-ish)
        -0.5f, -0.5f, -0.5f,  0.20f, 0.40f, 0.85f,
         0.5f, -0.5f, -0.5f,  0.25f, 0.45f, 0.90f,
         0.5f,  0.5f, -0.5f,  0.30f, 0.50f, 0.95f,
         0.5f,  0.5f, -0.5f,  0.30f, 0.50f, 0.95f,
        -0.5f,  0.5f, -0.5f,  0.20f, 0.40f, 0.90f,
        -0.5f, -0.5f, -0.5f,  0.20f, 0.40f, 0.85f,

        // Left face (green-ish)
        -0.5f,  0.5f,  0.5f,  0.25f, 0.85f, 0.45f,
        -0.5f,  0.5f, -0.5f,  0.30f, 0.80f, 0.40f,
        -0.5f, -0.5f, -0.5f,  0.20f, 0.75f, 0.35f,
        -0.5f, -0.5f, -0.5f,  0.20f, 0.75f, 0.35f,
        -0.5f, -0.5f,  0.5f,  0.25f, 0.80f, 0.40f,
        -0.5f,  0.5f,  0.5f,  0.25f, 0.85f, 0.45f,

        // Right face (yellow-ish)
         0.5f,  0.5f,  0.5f,  0.95f, 0.85f, 0.25f,
         0.5f,  0.5f, -0.5f,  0.90f, 0.80f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.85f, 0.75f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.85f, 0.75f, 0.20f,
         0.5f, -0.5f,  0.5f,  0.90f, 0.80f, 0.25f,
         0.5f,  0.5f,  0.5f,  0.95f, 0.85f, 0.25f,

        // Bottom face (orange-ish)
        -0.5f, -0.5f, -0.5f,  0.95f, 0.55f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.90f, 0.50f, 0.15f,
         0.5f, -0.5f,  0.5f,  0.95f, 0.60f, 0.25f,
         0.5f, -0.5f,  0.5f,  0.95f, 0.60f, 0.25f,
        -0.5f, -0.5f,  0.5f,  0.90f, 0.55f, 0.20f,
        -0.5f, -0.5f, -0.5f,  0.95f, 0.55f, 0.20f,

        // Top face (purple-ish)
        -0.5f,  0.5f, -0.5f,  0.65f, 0.30f, 0.90f,
         0.5f,  0.5f, -0.5f,  0.70f, 0.35f, 0.95f,
         0.5f,  0.5f,  0.5f,  0.75f, 0.40f, 1.00f,
         0.5f,  0.5f,  0.5f,  0.75f, 0.40f, 1.00f,
        -0.5f,  0.5f,  0.5f,  0.60f, 0.30f, 0.95f,
        -0.5f,  0.5f, -0.5f,  0.65f, 0.30f, 0.90f,
    };
  // clang-format on

  // ── Grid / floor vertex data ────────────────────────────────
  constexpr int GRID_HALF = 10;
  constexpr float GRID_STEP = 1.0f;
  constexpr int GRID_LINES = (GRID_HALF * 2 + 1) * 2; // lines along X + Z
  constexpr int GRID_VERTS = GRID_LINES * 2;          // 2 verts per line
  float gridVertices[GRID_VERTS * 6];                 // pos(3) + color(3)

  int idx = 0;
  for (int i = -GRID_HALF; i <= GRID_HALF; ++i) {
    float t = static_cast<float>(i) * GRID_STEP;
    float grey = (i == 0) ? 0.55f : 0.30f;

    // Line along Z
    gridVertices[idx++] = t;
    gridVertices[idx++] = 0.0f;
    gridVertices[idx++] = -GRID_HALF * GRID_STEP;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = t;
    gridVertices[idx++] = 0.0f;
    gridVertices[idx++] = GRID_HALF * GRID_STEP;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;

    // Line along X
    gridVertices[idx++] = -GRID_HALF * GRID_STEP;
    gridVertices[idx++] = 0.0f;
    gridVertices[idx++] = t;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = GRID_HALF * GRID_STEP;
    gridVertices[idx++] = 0.0f;
    gridVertices[idx++] = t;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
    gridVertices[idx++] = grey;
  }

  // ── Cube VAO / VBO ──────────────────────────────────────────
  unsigned int cubeVAO, cubeVBO;
  glGenVertexArrays(1, &cubeVAO);
  glGenBuffers(1, &cubeVBO);

  glBindVertexArray(cubeVAO);
  glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // color attribute
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // ── Grid VAO / VBO ──────────────────────────────────────────
  unsigned int gridVAO, gridVBO;
  glGenVertexArrays(1, &gridVAO);
  glGenBuffers(1, &gridVBO);

  glBindVertexArray(gridVAO);
  glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(gridVertices), gridVertices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // ═══════════════════════════════════════════════════════════
  // Render loop
  // ═══════════════════════════════════════════════════════════
  while (!glfwWindowShouldClose(window)) {
    // ── Per-frame time logic ────────────────────────────────
    auto currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    // ── Input ───────────────────────────────────────────────
    processInput(window);

    // ── Render ──────────────────────────────────────────────
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();

    // Camera / view transformation
    glm::mat4 view = camera.getViewMatrix();
    shader.setMat4("view", view);

    // Projection
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection =
        glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);
    shader.setMat4("projection", projection);

    // ── Draw grid (identity model) ──────────────────────────
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);

    glBindVertexArray(gridVAO);
    glDrawArrays(GL_LINES, 0, GRID_VERTS);

    // ── Draw spinning cube ──────────────────────────────────
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.6f, 0.0f));
    model = glm::rotate(model, currentFrame, glm::vec3(0.0f, 1.0f, 0.0f));
    model =
        glm::rotate(model, currentFrame * 0.4f, glm::vec3(1.0f, 0.0f, 0.0f));
    shader.setMat4("model", model);

    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ── Swap buffers & poll events ──────────────────────────
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // ── Cleanup ─────────────────────────────────────────────────
  glDeleteVertexArrays(1, &cubeVAO);
  glDeleteBuffers(1, &cubeVBO);
  glDeleteVertexArrays(1, &gridVAO);
  glDeleteBuffers(1, &gridVBO);

  glfwTerminate();
  return 0;
}
