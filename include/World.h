#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "Camera.h"
#include "Drawable.h"
#include "Input.h"
#include "Light.h"
#include "ShadowMap.h"
#include "Window.h"

class World
{
  public:
    explicit World(Window& window);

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
        return camera;
    }
    const std::vector<std::shared_ptr<Light>>& getLights() const
    {
        return lights;
    }

  private:
    Window& window;
    Camera camera;
    Input input;
    ShadowMap shadowMap;

    std::vector<std::shared_ptr<Drawable>> objects;
    std::vector<std::shared_ptr<Light>> lights;

    glm::mat4 computeLightSpaceMatrix() const;
};
