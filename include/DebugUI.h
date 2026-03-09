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
    void init(GLFWwindow* window);
    void shutdown();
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
