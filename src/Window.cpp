#include "Window.h"
#include <iostream>

Window::Window(int width, int height, const std::string& title)
    : m_window(nullptr), m_width(width), m_height(height), m_title(title) {}

Window::~Window() {
  if (m_window) {
    glfwDestroyWindow(m_window);
  }
  glfwTerminate();
}

bool Window::init() {
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW\n";
    return false;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  m_window = glfwCreateWindow(m_width, m_height, m_title.c_str(), nullptr, nullptr);
  if (!m_window) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(m_window);
  glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
  glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::cerr << "Failed to initialise GLAD\n";
    return false;
  }

  return true;
}

bool Window::shouldClose() const { return m_window ? glfwWindowShouldClose(m_window) : true; }

void Window::swapBuffers() const {
  if (m_window) {
    glfwSwapBuffers(m_window);
  }
}

void Window::pollEvents() const { glfwPollEvents(); }

void Window::getFramebufferSize(int& width, int& height) const {
  if (m_window) {
    glfwGetFramebufferSize(m_window, &width, &height);
  } else {
    width = 0;
    height = 0;
  }
}

void Window::framebufferSizeCallback(GLFWwindow*, int width, int height) { glViewport(0, 0, width, height); }
