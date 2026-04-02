#include "core/Window.h"
#include "scene/World.h"

constexpr unsigned int SCR_WIDTH = 1280;
constexpr unsigned int SCR_HEIGHT = 720;

int main()
{
    Window window(SCR_WIDTH, SCR_HEIGHT, "TinyGameEngine");
    if (!window.init())
    {
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // ── Setup the world ────────────────────────────────────────────
    World world(window);
    world.loadDemoScene();

    // ── Main loop ──────────────────────────────────────────────────
    float lastFrame = 0.0f;

    while (!window.shouldClose())
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;
        lastFrame = currentFrame;

        world.update(dt);
        world.render();

        window.swapBuffers();
        window.pollEvents();
    }

    return 0;
}
