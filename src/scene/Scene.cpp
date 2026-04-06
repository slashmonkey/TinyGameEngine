#include "scene/Scene.h"

#include <algorithm>

#include "scene/Cube.h"
#include "scene/Grid.h"
#include "scene/LampCube.h"
#include "scene/LitCube.h"
#include "scene/ModelInstance.h"
#include "scene/PBRCube.h"
#include "scene/PBRModelInstance.h"
#include "scene/PBRSphere.h"
#include "scene/SkinnedModel.h"

Scene::Scene()
    : camera(glm::vec3(0.0f, 1.5f, 5.0f))
    , skybox({"assets/sky_39_2k/sky_39_cubemap_2k/px.png",
              "assets/sky_39_2k/sky_39_cubemap_2k/nx.png",
              "assets/sky_39_2k/sky_39_cubemap_2k/py.png",
              "assets/sky_39_2k/sky_39_cubemap_2k/ny.png",
              "assets/sky_39_2k/sky_39_cubemap_2k/pz.png",
              "assets/sky_39_2k/sky_39_cubemap_2k/nz.png"})
{
}

void Scene::addObject(std::shared_ptr<Drawable> obj)
{
    objects.push_back(std::move(obj));
}

void Scene::removeObject(const std::shared_ptr<Drawable>& obj)
{
    objects.erase(std::remove(objects.begin(), objects.end(), obj), objects.end());
}

void Scene::addLight(std::shared_ptr<Light> light)
{
    lights.push_back(std::move(light));
}

void Scene::removeLight(const std::shared_ptr<Light>& light)
{
    lights.erase(std::remove(lights.begin(), lights.end(), light), lights.end());
}

void Scene::update(float dt)
{
    for (auto& obj : objects)
    {
        obj->update(dt);
    }
}

void Scene::loadDemoScene()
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
                                                glm::vec3(0.8f, 0.8f, 0.8f), // diffuse
                                                glm::vec3(0.9f, 0.9f, 0.9f) // specular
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
    auto mannequin = std::make_shared<SkinnedModel>(
        "assets/KayKit_Character_Animations/Animations/gltf/Rig_Medium/Rig_Medium_MovementBasic.glb");
    mannequin->setTexture("assets/KayKit_Character_Animations/Mannequin Character/Textures/mannequin_texture.png");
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
}
