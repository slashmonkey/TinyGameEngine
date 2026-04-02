#include "scene/World.h"

#include <GLFW/glfw3.h>
#include <algorithm>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "scene/Cube.h"
#include "scene/Grid.h"
#include "scene/LampCube.h"
#include "scene/Light.h"
#include "scene/LitCube.h"
#include "scene/ModelInstance.h"
#include "scene/PBRCube.h"
#include "scene/PBRModelInstance.h"
#include "scene/PBRSphere.h"
#include "scene/Skybox.h"

World::World(Window& window)
    : window_(window)
    , camera_(glm::vec3(0.0f, 1.5f, 5.0f))
    , input_(camera_, 1280.0f, 720.0f)
    , postProcessor_(1280, 720, /*threshold=*/1.0f, /*iterations=*/6, /*strength=*/0.3f)
    , skybox_({"assets/sky_39_2k/sky_39_cubemap_2k/px.png",
               "assets/sky_39_2k/sky_39_cubemap_2k/nx.png",
               "assets/sky_39_2k/sky_39_cubemap_2k/py.png",
               "assets/sky_39_2k/sky_39_cubemap_2k/ny.png",
               "assets/sky_39_2k/sky_39_cubemap_2k/pz.png",
               "assets/sky_39_2k/sky_39_cubemap_2k/nz.png"})
{
    // Wire up window events to input handler
    window_.setEventCallback(
        [this](Event& e)
        {
            input_.onEvent(e);
        });

    debugUI_.init(window_.getGLFWWindow());

    // Start in camera mode — capture the cursor immediately
    glfwSetInputMode(window_.getGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

World::~World()
{
    debugUI_.shutdown();
}

// ── Object management ────────────────────────────────────────────
void World::addObject(std::shared_ptr<Drawable> obj)
{
    objects_.push_back(std::move(obj));
}

void World::removeObject(const std::shared_ptr<Drawable>& obj)
{
    objects_.erase(std::remove(objects_.begin(), objects_.end(), obj), objects_.end());
}

// ── Light management ─────────────────────────────────────────────
void World::addLight(std::shared_ptr<Light> light)
{
    lights_.push_back(std::move(light));
}

void World::removeLight(const std::shared_ptr<Light>& light)
{
    lights_.erase(std::remove(lights_.begin(), lights_.end(), light), lights_.end());
}

void World::loadDemoScene()
{
    // ── Floor (placed below the grid at y=0) ─────────────────────────
    auto floor = std::make_shared<ModelInstance>("assets/floor/floor.obj");
    floor->position = glm::vec3(0.0f, 1.0f, 0.0f); // top surface of quad at y=0
    floor->scale = glm::vec3(10.0f, 1.0f, 10.0f); // 20x20 world units
    addObject(floor);

    addObject(std::make_shared<Grid>());

    // 1. Unlit cube (left)
    auto unlitCube = std::make_shared<Cube>();
    unlitCube->position = glm::vec3(-2.0f, 0.6f, 0.0f);
    addObject(unlitCube);

    // 2. Gold lit cube (center)
    auto goldCube = std::make_shared<LitCube>();
    goldCube->position = glm::vec3(0.0f, 0.6f, 0.0f);
    goldCube->setMaterial(std::make_shared<Material>(glm::vec3(0.24725f, 0.1995f, 0.0745f),
                                                     glm::vec3(0.75164f, 0.60648f, 0.22648f),
                                                     glm::vec3(0.628281f, 0.555802f, 0.366065f),
                                                     51.2f));
    addObject(goldCube);

    // 3. PBR cube (right)
    auto pbrCube = std::make_shared<PBRCube>();
    pbrCube->position = glm::vec3(2.0f, 0.6f, 0.0f);
    pbrCube->setMaterial(std::make_shared<PBRMaterial>(glm::vec3(0.5f, 0.0f, 0.0f), 0.8f, 0.2f, 1.0f));
    addObject(pbrCube);

    // 4. PBR sphere with rusted-iron textures
    auto ironSphere = std::make_shared<PBRSphere>("assets/rustediron");
    ironSphere->position = glm::vec3(0.0f, 1.0f, -3.0f);
    ironSphere->scale = glm::vec3(1.0f);
    addObject(ironSphere);

    // Make the directional light much brighter so its shadow creates a deeper contrast
    addLight(std::make_shared<DirectionalLight>(glm::vec3(-0.3f, -0.8f, -1.0f),
                                                glm::vec3(0.05f, 0.05f, 0.05f), // ambient
                                                glm::vec3(0.8f, 0.8f, 0.8f), // diffuse (was 0.4)
                                                glm::vec3(0.9f, 0.9f, 0.9f) // specular (was 0.5)
                                                ));

    // Helper: add a point light AND a matching lamp-cube in one call.
    auto addPointLight = [&](std::shared_ptr<PointLight> pl)
    {
        addObject(std::make_shared<LampCube>(pl)); // cube marker
        addLight(std::move(pl)); // lighting source
    };

    // Dimmer environmental point lights so they don't wash out the directional shadow
    addPointLight(std::make_shared<PointLight>(
        glm::vec3(1.2f, 1.0f, 2.0f), glm::vec3(0.05f), glm::vec3(0.3f, 0.3f, 0.3f), glm::vec3(0.4f, 0.4f, 0.4f)));

    // Red-orange point light
    addPointLight(std::make_shared<PointLight>(glm::vec3(-3.0f, 1.5f, 1.0f),
                                               glm::vec3(0.05f, 0.01f, 0.01f),
                                               glm::vec3(0.4f, 0.12f, 0.02f),
                                               glm::vec3(0.4f, 0.16f, 0.04f)));

    // Cyan-blue point light
    addPointLight(std::make_shared<PointLight>(glm::vec3(0.0f, 2.0f, -3.0f),
                                               glm::vec3(0.01f, 0.03f, 0.05f),
                                               glm::vec3(0.02f, 0.24f, 0.4f),
                                               glm::vec3(0.04f, 0.28f, 0.4f)));

    // Purple-violet point light
    addPointLight(std::make_shared<PointLight>(glm::vec3(4.5f, 1.0f, 1.0f),
                                               glm::vec3(0.02f, 0.01f, 0.05f),
                                               glm::vec3(0.26f, 0.04f, 0.4f),
                                               glm::vec3(0.32f, 0.08f, 0.4f)));

    // ── Mannequin (FBX with texture) ────────────────────────────────
    auto mannequin = std::make_shared<ModelInstance>(
        "assets/KayKit_Character_Animations/Mannequin Character/characters/Mannequin_Medium.fbx");
    mannequin->position = glm::vec3(4.0f, 0.0f, 0.0f); // right of the cubes
    mannequin->scale = glm::vec3(1.0f); // FBX is already in metres
    addObject(mannequin);

    // ── Robo-Shiba (FBX with PBR textures) ─────────────────────────
    auto roboShiba =
        std::make_shared<PBRModelInstance>("assets/robo-shiba/source/Shiba_Inu.fbx", "assets/robo-shiba/textures");
    roboShiba->position = glm::vec3(-4.0f, 0.0f, 0.0f); // left of the cubes
    roboShiba->scale = glm::vec3(0.016f); // Matches the height of the Mannequin
    addObject(roboShiba);

    // ── Material Ball (glTF, packed ORM textures) ─────────────────────
    auto matBall = std::make_shared<PBRModelInstance>("assets/material_ball_in_3d-coat/scene.gltf",
                                                      "assets/material_ball_in_3d-coat/textures",
                                                      /*packedORM=*/true);
    matBall->position = glm::vec3(2.0f, 0.8f, 1.0f);
    matBall->scale = glm::vec3(0.1f);
    addObject(matBall);

    // NOTE: Removed the 3 point lights tightly surrounding the Robo-Shiba.
    // They were directly illuminating the floor behind the robot, which completely
    // washed out the directional shadow and made it look pale/invisible.
}

// ── Per-frame update (input, animation logic) ────────────────────
void World::update(float dt)
{
    dt_ = dt;
    input_.processKeyboard(window_.getGLFWWindow(), dt);
    for (auto& obj : objects_)
    {
        obj->update(dt);
    }
}

// ── Light-space matrix for shadow mapping ────────────────────────
// Builds an orthographic frustum that covers the playable scene volume
// by "looking from" the first directional light's position.
glm::mat4 World::computeLightSpaceMatrix() const
{
    // Find the first directional light
    glm::vec3 lightDir(-0.2f, -1.0f, -0.3f); // fallback
    for (const auto& l : lights_)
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

// ── Render ───────────────────────────────────────────────────────
void World::render()
{
    // ── Pass 1: Shadow map ────────────────────────────────────────
    glm::mat4 lsm = computeLightSpaceMatrix();

    shadowMap_.beginDepthPass(lsm);
    for (const auto& obj : objects_)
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

    glm::mat4 view = camera_.getViewMatrix();
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection = glm::perspective(glm::radians(camera_.Zoom), aspect, 0.1f, 100.0f);

    RenderContext ctx{view,
                      projection,
                      camera_.Position,
                      lights_,
                      lsm,
                      ShadowMap::TEXTURE_UNIT,
                      postProcessor_.threshold(),
                      shadowMap_.lightSize(),
                      shadowMap_.usePCSS(),
                      skybox_.irradianceMap(),
                      skybox_.prefilteredMap(),
                      skybox_.brdfLUT()};
    for (const auto& obj : objects_)
    {
        obj->draw(ctx);
    }

    // ── Skybox (drawn last, only fills pixels with depth = 1.0) ─────────
    // Strip translation from the view matrix so the skybox appears infinitely far
    glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
    skybox_.draw(skyboxView, projection);

    // ── Pass 3: Bloom extract + blur + composite to screen ────────────
    postProcessor_.render();

    // ── Pass 3: Debug UI (ImGui overlay) ─────────────────────────────
    debugUI_.render(dt_, lights_, objects_, shadowMap_, camera_, postProcessor_);
}
