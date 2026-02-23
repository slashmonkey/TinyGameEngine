#include "Input.h"

#include <GLFW/glfw3.h>

Input::Input(Camera& camera, float screenWidth, float screenHeight)
    : m_camera(camera), m_lastX(screenWidth / 2.0f), m_lastY(screenHeight / 2.0f), m_firstMouse(true) {}

void Input::registerCallbacks(GLFWwindow* window) {
  glfwSetWindowUserPointer(window, this);
  glfwSetCursorPosCallback(window, Input::onMouseMove);
  glfwSetScrollCallback(window, Input::onScroll);
}

void Input::processKeyboard(GLFWwindow* window, float deltaTime) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::FORWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::BACKWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::LEFT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::RIGHT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::UP, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    m_camera.processKeyboard(CameraMovement::DOWN, deltaTime);
}

void Input::onMouseMove(GLFWwindow* window, double xpos, double ypos) {
  auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
  if (input)
    input->handleMouseMove(static_cast<float>(xpos), static_cast<float>(ypos));
}

void Input::onScroll(GLFWwindow* window, double /*xoffset*/, double yoffset) {
  auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
  if (input)
    input->handleScroll(static_cast<float>(yoffset));
}

void Input::handleMouseMove(float xpos, float ypos) {
  if (m_firstMouse) {
    m_lastX = xpos;
    m_lastY = ypos;
    m_firstMouse = false;
  }

  float xOffset = xpos - m_lastX;
  float yOffset = m_lastY - ypos; // y is inverted in screen space
  m_lastX = xpos;
  m_lastY = ypos;

  m_camera.processMouseMovement(xOffset, yOffset);
}

void Input::handleScroll(float yoffset) { m_camera.processMouseScroll(yoffset); }
