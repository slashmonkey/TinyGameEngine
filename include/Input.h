#pragma once

#include <GLFW/glfw3.h>

#include "Camera.h"
#include "Events.h"

class Input
{
  public:
    Input(Camera& camera, float screenWidth, float screenHeight);

    void onEvent(Event& e);

    void processKeyboard(GLFWwindow* window, float deltaTime);

  private:
    Camera& m_camera;

    float m_lastX;
    float m_lastY;
    bool m_firstMouse;

    bool onMouseMoved(MouseMovedEvent& e);
    bool onMouseScrolled(MouseScrolledEvent& e);
};
