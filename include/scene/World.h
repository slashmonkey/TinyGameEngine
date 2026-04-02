#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "scene/Camera.h"
#include "ui/DebugUI.h"
#include "scene/Drawable.h"
#include "core/Input.h"
#include "scene/Light.h"
#include "render/PostProcessor.h"
#include "scene/Skybox.h"
#include "render/ShadowMap.h"
#include "core/Window.h"

class World
{
  public:
    explicit World(Window& window);
    ~World();

    // ── Object management ─────────────────────────────────────────
    void addObject(std::shared_ptr<Drawable> obj);
    void removeObject(const std::shared_ptr<Drawable>& obj);

    // ── Light management ──────────────────────────────────────────
    void addLight(std::shared_ptr<Light> light);
    void removeLight(const std::shared_ptr<Light>& light);

    // ── Per-frame API ─────────────────────────────────────────────
    void loadDemoScene();
    void update(float dt);
    void render();

    // ── Accessors ─────────────────────────────────────────────────
    Camera& getCamera()
    {
        return camera_;
    }
    const std::vector<std::shared_ptr<Light>>& getLights() const
    {
        return lights_;
    }
    std::vector<std::shared_ptr<Light>>& getLights()
    {
        return lights_;
    }
    std::vector<std::shared_ptr<Drawable>>& getObjects()
    {
        return objects_;
    }

  private:
    Window& window_;
    Camera camera_;
    Input input_;
    ShadowMap shadowMap_;
    PostProcessor postProcessor_;
    DebugUI debugUI_;
    Skybox skybox_;

    std::vector<std::shared_ptr<Drawable>> objects_;
    std::vector<std::shared_ptr<Light>> lights_;

    float dt_ = 0.0f; // last frame delta-time, forwarded to DebugUI

    glm::mat4 computeLightSpaceMatrix() const;
};
