#pragma once

#include <GLFW/glfw3.h>
#include <functional>
#include <glad/glad.h>
#include <string>

#include "Events.h"

class Window
{
  public:
    using EventCallbackFn = std::function<void(Event&)>;

    Window(unsigned int width, unsigned int height, const std::string& title);
    ~Window();

    bool init();
    bool shouldClose() const;
    void swapBuffers() const;
    void pollEvents() const;

    GLFWwindow* getGLFWWindow() const
    {
        return m_window;
    }
    void getFramebufferSize(int& width, int& height) const;

    inline void setEventCallback(const EventCallbackFn& callback)
    {
        m_Data.EventCallback = callback;
    }

  private:
    GLFWwindow* m_window;

    struct WindowData
    {
        std::string Title;
        unsigned int Width, Height;
        EventCallbackFn EventCallback;
    };
    WindowData m_Data;
};
