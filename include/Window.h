#pragma once

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <string>

class Window {
public:
  Window(int width, int height, const std::string& title);
  ~Window();

  bool init();
  bool shouldClose() const;
  void swapBuffers() const;
  void pollEvents() const;

  GLFWwindow* getGLFWWindow() const { return m_window; }
  void getFramebufferSize(int& width, int& height) const;

private:
  static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

  GLFWwindow* m_window;
  int m_width;
  int m_height;
  std::string m_title;
};
