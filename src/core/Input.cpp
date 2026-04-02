#include "core/Input.h"

#include <GLFW/glfw3.h>

Input::Input(Camera& camera, float screenWidth, float screenHeight)
    : camera_(camera)
    , lastX_(screenWidth / 2.0f)
    , lastY_(screenHeight / 2.0f)
    , firstMouse_(true)
{
}

void Input::onEvent(Event& e)
{
    EventDispatcher dispatcher(e);
    dispatcher.dispatch<MouseMovedEvent>(
        [this](MouseMovedEvent& event)
        {
            return onMouseMoved(event);
        });
    dispatcher.dispatch<MouseScrolledEvent>(
        [this](MouseScrolledEvent& event)
        {
            return onMouseScrolled(event);
        });
}

bool Input::onMouseMoved(MouseMovedEvent& e)
{
    if (!cameraActive_)
        return false; // let ImGui have the event

    if (firstMouse_)
    {
        lastX_ = e.getX();
        lastY_ = e.getY();
        firstMouse_ = false;
    }

    float xOffset = e.getX() - lastX_;
    float yOffset = lastY_ - e.getY(); // y is inverted in screen space
    lastX_ = e.getX();
    lastY_ = e.getY();

    camera_.processMouseMovement(xOffset, yOffset);
    return true;
}

bool Input::onMouseScrolled(MouseScrolledEvent& e)
{
    if (!cameraActive_)
        return false;
    camera_.processMouseScroll(e.getYOffset());
    return true;
}

void Input::processKeyboard(GLFWwindow* window, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // ── F5: toggle camera / UI mouse mode ────────────────────────────
    bool f5Down = (glfwGetKey(window, GLFW_KEY_F5) == GLFW_PRESS);
    if (f5Down && !f5WasDown_)
        setCameraActive(window, !cameraActive_);
    f5WasDown_ = f5Down;

    if (!cameraActive_)
        return; // keyboard movement is camera-only

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera_.processKeyboard(CameraMovement::DOWN, deltaTime);
}

void Input::setCameraActive(GLFWwindow* window, bool active)
{
    cameraActive_ = active;
    if (active)
    {
        // Re-capture cursor; reset first-mouse so there's no jump
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        firstMouse_ = true;
    }
    else
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}
