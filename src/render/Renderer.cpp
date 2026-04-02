#include "render/Renderer.h"
#include "scene/Scene.h"
#include "ui/DebugUI.h"
#include "scene/Light.h"

#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

Renderer::Renderer(Window& window)
    : window_(window)
    , postProcessor_(1280, 720, /*threshold=*/1.0f, /*iterations=*/6, /*strength=*/0.3f)
{
}

glm::mat4 Renderer::computeLightSpaceMatrix(const Scene& scene) const
{
    // Find the first directional light
    glm::vec3 lightDir(-0.2f, -1.0f, -0.3f); // fallback
    for (const auto& l : scene.lights)
    {
        if (auto* d = dynamic_cast<DirectionalLight*>(l.get()))
        {
            lightDir = d->direction;
            break;
        }
    }

    // Place the "light camera" far enough back to cover the scene + long shadow
    glm::vec3 sceneCenter(0.0f, 0.0f, 0.0f);
    glm::vec3 lightPos = sceneCenter - glm::normalize(lightDir) * 30.0f;

    glm::mat4 lightView = glm::lookAt(lightPos, sceneCenter, glm::vec3(0.0f, 1.0f, 0.0f));

    // Wider ortho frustum to accommodate long grazing-angle shadows
    float halfW = 20.0f, halfH = 20.0f;
    glm::mat4 lightProj = glm::ortho(-halfW, halfW, -halfH, halfH, 1.0f, 70.0f);

    return lightProj * lightView;
}

void Renderer::render(Scene& scene, DebugUI* debugUI, float dt)
{
    // ── Pass 1: Shadow map ────────────────────────────────────────
    glm::mat4 lsm = computeLightSpaceMatrix(scene);

    shadowMap_.beginDepthPass(lsm);
    for (const auto& obj : scene.objects)
    {
        obj->drawDepth(shadowMap_.depthShader());
    }
    shadowMap_.endDepthPass();

    // ── Pass 2: Scene rendering (into HDR framebuffer) ───────────────
    int width, height;
    window_.getFramebufferSize(width, height);

    if (width != postProcessor_.width() || height != postProcessor_.height())
    {
        postProcessor_.resize(width, height);
    }

    // Redirect rendering into the HDR MRT framebuffer
    postProcessor_.bind();

    // Bind shadow depth texture to the reserved unit
    shadowMap_.bindToUnit();

    glm::mat4 view = scene.camera.getViewMatrix();
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection = glm::perspective(glm::radians(scene.camera.Zoom), aspect, 0.1f, 100.0f);

    RenderContext ctx{view,
                      projection,
                      scene.camera.Position,
                      scene.lights,
                      lsm,
                      ShadowMap::TEXTURE_UNIT,
                      postProcessor_.threshold(),
                      shadowMap_.lightSize(),
                      shadowMap_.usePCSS(),
                      scene.skybox.irradianceMap(),
                      scene.skybox.prefilteredMap(),
                      scene.skybox.brdfLUT()};
    
    for (const auto& obj : scene.objects)
    {
        obj->draw(ctx);
    }

    // ── Skybox (drawn last, only fills pixels with depth = 1.0) ─────────
    // Strip translation from the view matrix so the skybox appears infinitely far
    glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
    scene.skybox.draw(skyboxView, projection);

    // ── Pass 3: Bloom extract + blur + composite to screen ────────────
    postProcessor_.render();

    // ── Pass 4: Debug UI (ImGui overlay) ─────────────────────────────
    if (debugUI)
    {
        debugUI->render(dt, scene.lights, scene.objects, shadowMap_, scene.camera, postProcessor_);
    }
}
