#include "Window.h"

#include <iostream>

Window::Window(unsigned int width, unsigned int height, const std::string& title)
    : m_window(nullptr)
{
    m_Data.Title = title;
    m_Data.Width = width;
    m_Data.Height = height;
}

Window::~Window()
{
    if (m_window)
    {
        glfwDestroyWindow(m_window);
    }
    glfwTerminate();
}

bool Window::init()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    m_window = glfwCreateWindow(m_Data.Width, m_Data.Height, m_Data.Title.c_str(), nullptr, nullptr);
    if (!m_window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSetWindowUserPointer(m_window, &m_Data);

    // Set GLFW callbacks
    glfwSetWindowSizeCallback(m_window,
                              [](GLFWwindow* window, int width, int height)
                              {
                                  WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                  data.Width = width;
                                  data.Height = height;
                                  glViewport(0, 0, width, height);

                                  WindowResizeEvent event(width, height);
                                  if (data.EventCallback)
                                      data.EventCallback(event);
                              });

    glfwSetWindowCloseCallback(m_window,
                               [](GLFWwindow* window)
                               {
                                   WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                   WindowCloseEvent event;
                                   if (data.EventCallback)
                                       data.EventCallback(event);
                               });

    glfwSetKeyCallback(m_window,
                       [](GLFWwindow* window, int key, int scancode, int action, int mods)
                       {
                           WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                           if (!data.EventCallback)
                               return;

                           switch (action)
                           {
                               case GLFW_PRESS:
                               {
                                   KeyPressedEvent event(key, 0);
                                   data.EventCallback(event);
                                   break;
                               }
                               case GLFW_RELEASE:
                               {
                                   KeyReleasedEvent event(key);
                                   data.EventCallback(event);
                                   break;
                               }
                               case GLFW_REPEAT:
                               {
                                   KeyPressedEvent event(key, 1);
                                   data.EventCallback(event);
                                   break;
                               }
                           }
                       });

    glfwSetMouseButtonCallback(m_window,
                               [](GLFWwindow* window, int button, int action, int mods)
                               {
                                   WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                   if (!data.EventCallback)
                                       return;

                                   switch (action)
                                   {
                                       case GLFW_PRESS:
                                       {
                                           MouseButtonPressedEvent event(button);
                                           data.EventCallback(event);
                                           break;
                                       }
                                       case GLFW_RELEASE:
                                       {
                                           MouseButtonReleasedEvent event(button);
                                           data.EventCallback(event);
                                           break;
                                       }
                                   }
                               });

    glfwSetScrollCallback(m_window,
                          [](GLFWwindow* window, double xOffset, double yOffset)
                          {
                              WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                              MouseScrolledEvent event((float) xOffset, (float) yOffset);
                              if (data.EventCallback)
                                  data.EventCallback(event);
                          });

    glfwSetCursorPosCallback(m_window,
                             [](GLFWwindow* window, double xPos, double yPos)
                             {
                                 WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                 MouseMovedEvent event((float) xPos, (float) yPos);
                                 if (data.EventCallback)
                                     data.EventCallback(event);
                             });

    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialise GLAD\n";
        return false;
    }

    return true;
}

bool Window::shouldClose() const
{
    return m_window ? glfwWindowShouldClose(m_window) : true;
}

void Window::swapBuffers() const
{
    if (m_window)
    {
        glfwSwapBuffers(m_window);
    }
}

void Window::pollEvents() const
{
    glfwPollEvents();
}

void Window::getFramebufferSize(int& width, int& height) const
{
    if (m_window)
    {
        glfwGetFramebufferSize(m_window, &width, &height);
    }
    else
    {
        width = 0;
        height = 0;
    }
}
