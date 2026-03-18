#pragma once

#include <array>
#include <memory>
#include <vector>

struct GLFWwindow;
class Light;
class Drawable;
class ShadowMap;
class Camera;
class PostProcessor;

class DebugUI
{
  public:
    void init(GLFWwindow* window);
    void shutdown();
    void render(float dt,
                std::vector<std::shared_ptr<Light>>& lights,
                std::vector<std::shared_ptr<Drawable>>& objects,
                ShadowMap& shadowMap,
                Camera& camera,
                PostProcessor& postProcessor);

  private:
    static constexpr int FPS_SAMPLES = 128;
    std::array<float, FPS_SAMPLES> frameTimes_{};
    std::array<float, FPS_SAMPLES> fpsSamples_{};
    int frameIndex_ = 0;

    void drawPerformancePanel(float dt);
    void drawLightsPanel(std::vector<std::shared_ptr<Light>>& lights);
    void drawScenePanel(std::vector<std::shared_ptr<Drawable>>& objects, Camera& camera);
    void drawShadowPanel(ShadowMap& shadowMap);
    void drawPostProcessPanel(PostProcessor& postProcessor);

    int selectedObject_ = -1; // index into the objects vector; -1 = nothing selected
};
