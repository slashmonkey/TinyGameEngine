#include "Input.h"

#include <GLFW/glfw3.h>

Input::Input(Camera& camera, float screenWidth, float screenHeight)
    : m_camera(camera)
    , m_lastX(screenWidth / 2.0f)
    , m_lastY(screenHeight / 2.0f)
    , m_firstMouse(true)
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
    if (m_firstMouse)
    {
        m_lastX = e.getX();
        m_lastY = e.getY();
        m_firstMouse = false;
    }

    float xOffset = e.getX() - m_lastX;
    float yOffset = m_lastY - e.getY(); // y is inverted in screen space
    m_lastX = e.getX();
    m_lastY = e.getY();

    m_camera.processMouseMovement(xOffset, yOffset);
    return true;
}

bool Input::onMouseScrolled(MouseScrolledEvent& e)
{
    m_camera.processMouseScroll(e.getYOffset());
    return true;
}

void Input::processKeyboard(GLFWwindow* window, float deltaTime)
{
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
