#pragma once

#include <glm/glm.hpp>
#include "render/ShadowMap.h"
#include "render/PostProcessor.h"
#include "core/Window.h"

class Scene;
class DebugUI;

class Renderer
{
public:
    explicit Renderer(Window& window);
    ~Renderer() = default;

    // Renders the scene (shadow pass, post-processing, overlay UI)
    void render(Scene& scene, DebugUI* debugUI, float dt);

    // Accessors for UI or external managers
    ShadowMap& getShadowMap() { return shadowMap_; }
    PostProcessor& getPostProcessor() { return postProcessor_; }

private:
    Window& window_;
    ShadowMap shadowMap_;
    PostProcessor postProcessor_;

    // Computes a light-space matrix for the first directional light
    glm::mat4 computeLightSpaceMatrix(const Scene& scene) const;
};
