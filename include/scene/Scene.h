#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "scene/Camera.h"
#include "scene/Drawable.h"
#include "scene/Light.h"
#include "scene/Skybox.h"

class Scene
{
  public:
    Scene();
    ~Scene() = default;

    // ── Object management ─────────────────────────────────────────
    void addObject(std::shared_ptr<Drawable> obj);
    void removeObject(const std::shared_ptr<Drawable>& obj);

    // ── Light management ──────────────────────────────────────────
    void addLight(std::shared_ptr<Light> light);
    void removeLight(const std::shared_ptr<Light>& light);

    // ── Per-frame API ─────────────────────────────────────────────
    void loadDemoScene();
    void update(float dt);

    // ── Public Fields (For rendering / interaction) ───────────────
    Camera camera;
    Skybox skybox;
    std::vector<std::shared_ptr<Drawable>> objects;
    std::vector<std::shared_ptr<Light>> lights;
};
