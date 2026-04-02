#include <GLFW/glfw3.h>

#include "core/Input.h"
#include "core/Window.h"

#include "render/Renderer.h"
#include "scene/Scene.h"
#include "ui/DebugUI.h"

constexpr unsigned int SCR_WIDTH = 1280;
constexpr unsigned int SCR_HEIGHT = 720;

int main()
{
    Window window(SCR_WIDTH, SCR_HEIGHT, "TinyGameEngine");
    if (!window.init())
        return -1;

    glEnable(GL_DEPTH_TEST);

    Scene scene;
    scene.loadDemoScene();

    Input input(scene.camera, SCR_WIDTH, SCR_HEIGHT);
    window.setEventCallback(
        [&input](Event& e)
        {
            input.onEvent(e);
        });
    glfwSetInputMode(window.getGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    Renderer renderer(window);

    DebugUI debugUI;
    debugUI.init(window.getGLFWWindow());

    float lastFrame = 0.0f;

    while (!window.shouldClose())
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;
        lastFrame = currentFrame;

        input.processKeyboard(window.getGLFWWindow(), dt);
        scene.update(dt);

        renderer.render(scene, &debugUI, dt);

        window.swapBuffers();
        window.pollEvents();
    }

    debugUI.shutdown();
    return 0;
}
