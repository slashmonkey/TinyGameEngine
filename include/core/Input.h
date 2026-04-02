#pragma once

#include <GLFW/glfw3.h>

#include "core/Events.h"

#include "scene/Camera.h"

class Input
{
  public:
    Input(Camera& camera, float screenWidth, float screenHeight);

    void onEvent(Event& e);
    void processKeyboard(GLFWwindow* window, float deltaTime);

    // Toggle camera vs. UI mouse mode
    void setCameraActive(GLFWwindow* window, bool active);
    bool isCameraActive() const
    {
        return cameraActive_;
    }

  private:
    Camera& camera_;

    float lastX_;
    float lastY_;
    bool firstMouse_;
    bool cameraActive_ = true;
    bool f5WasDown_ = false;

    bool onMouseMoved(MouseMovedEvent& e);
    bool onMouseScrolled(MouseScrolledEvent& e);
};
