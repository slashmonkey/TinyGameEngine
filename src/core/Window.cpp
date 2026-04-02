#include "core/Window.h"

#include <iostream>

Window::Window(unsigned int width, unsigned int height, const std::string& title)
    : window_(nullptr)
{
    data_.Title = title;
    data_.Width = width;
    data_.Height = height;
}

Window::~Window()
{
    if (window_)
    {
        glfwDestroyWindow(window_);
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

    window_ = glfwCreateWindow(data_.Width, data_.Height, data_.Title.c_str(), nullptr, nullptr);
    if (!window_)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSetWindowUserPointer(window_, &data_);

    // Set GLFW callbacks
    glfwSetWindowSizeCallback(window_,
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

    glfwSetWindowCloseCallback(window_,
                               [](GLFWwindow* window)
                               {
                                   WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                   WindowCloseEvent event;
                                   if (data.EventCallback)
                                       data.EventCallback(event);
                               });

    glfwSetKeyCallback(window_,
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

    glfwSetMouseButtonCallback(window_,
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

    glfwSetScrollCallback(window_,
                          [](GLFWwindow* window, double xOffset, double yOffset)
                          {
                              WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                              MouseScrolledEvent event((float) xOffset, (float) yOffset);
                              if (data.EventCallback)
                                  data.EventCallback(event);
                          });

    glfwSetCursorPosCallback(window_,
                             [](GLFWwindow* window, double xPos, double yPos)
                             {
                                 WindowData& data = *(WindowData*) glfwGetWindowUserPointer(window);
                                 MouseMovedEvent event((float) xPos, (float) yPos);
                                 if (data.EventCallback)
                                     data.EventCallback(event);
                             });

    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialise GLAD\n";
        return false;
    }

    return true;
}

bool Window::shouldClose() const
{
    return window_ ? glfwWindowShouldClose(window_) : true;
}

void Window::swapBuffers() const
{
    if (window_)
    {
        glfwSwapBuffers(window_);
    }
}

void Window::pollEvents() const
{
    glfwPollEvents();
}

void Window::getFramebufferSize(int& width, int& height) const
{
    if (window_)
    {
        glfwGetFramebufferSize(window_, &width, &height);
    }
    else
    {
        width = 0;
        height = 0;
    }
}
