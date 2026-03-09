#pragma once

#include <memory>
#include <vector>

// Forward declarations — callers need not include imgui.h
struct GLFWwindow;
class Light;
class Drawable;
class ShadowMap;
class Camera;

class DebugUI
{
  public:
    // Call once after the OpenGL context and GLFW window exist.
    void init(GLFWwindow* window);

    // Call once at application shutdown (before glfwTerminate).
    void shutdown();

    // Call every frame — between World::render() and window.swapBuffers().
    // Builds and submits all ImGui panels for this frame.
    void render(float dt,
                std::vector<std::shared_ptr<Light>>& lights,
                std::vector<std::shared_ptr<Drawable>>& objects,
                ShadowMap& shadowMap,
                Camera& camera);

  private:
    void drawPerformancePanel(float dt);
    void drawLightsPanel(std::vector<std::shared_ptr<Light>>& lights);
    void drawScenePanel(std::vector<std::shared_ptr<Drawable>>& objects);
    void drawShadowPanel(ShadowMap& shadowMap);
    void drawCameraPanel(Camera& camera);
};
