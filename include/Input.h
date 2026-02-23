#pragma once

#include <GLFW/glfw3.h>

#include "Camera.h"

class Input {
public:
  Input(Camera& camera, float screenWidth, float screenHeight);

  void registerCallbacks(GLFWwindow* window);

  void processKeyboard(GLFWwindow* window, float deltaTime);

private:
  Camera& m_camera;

  float m_lastX;
  float m_lastY;
  bool m_firstMouse;

  static void onMouseMove(GLFWwindow* window, double xpos, double ypos);
  static void onScroll(GLFWwindow* window, double xoffset, double yoffset);

  void handleMouseMove(float xpos, float ypos);
  void handleScroll(float yoffset);
};
