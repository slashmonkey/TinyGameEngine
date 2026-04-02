#include "ui/DebugUI.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
// clang-format off
#include <ImGuizmo.h>
// clang-format on
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <string>

#include "render/PostProcessor.h"
#include "render/ShadowMap.h"
#include "scene/Camera.h"
#include "scene/Drawable.h"
#include "scene/Light.h"

void DebugUI::init(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 5.0f;
    style.ScrollbarRounding = 5.0f;
    style.FramePadding = ImVec2(6, 4);
    style.ItemSpacing = ImVec2(8, 5);
    style.WindowPadding = ImVec2(10, 10);
    style.WindowBorderSize = 0.0f;

    auto* c = style.Colors;
    c[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.13f, 0.17f, 1.00f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.00f, 0.47f, 0.40f, 1.00f);
    c[ImGuiCol_Header] = ImVec4(0.00f, 0.47f, 0.40f, 0.55f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.60f, 0.52f, 0.80f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.00f, 0.70f, 0.60f, 1.00f);
    c[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.14f, 0.18f, 1.00f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.15f, 0.20f, 0.26f, 1.00f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.00f, 0.47f, 0.40f, 0.55f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.00f, 0.75f, 0.65f, 1.00f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 0.90f, 0.78f, 1.00f);
    c[ImGuiCol_Button] = ImVec4(0.00f, 0.47f, 0.40f, 0.70f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.00f, 0.60f, 0.52f, 1.00f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.00f, 0.75f, 0.65f, 1.00f);
    c[ImGuiCol_CheckMark] = ImVec4(0.00f, 0.90f, 0.78f, 1.00f);
    c[ImGuiCol_Tab] = ImVec4(0.08f, 0.13f, 0.17f, 1.00f);
    c[ImGuiCol_TabHovered] = ImVec4(0.00f, 0.60f, 0.52f, 0.80f);
    c[ImGuiCol_TabSelected] = ImVec4(0.00f, 0.47f, 0.40f, 1.00f);
    c[ImGuiCol_SeparatorHovered] = ImVec4(0.00f, 0.75f, 0.65f, 1.00f);
    c[ImGuiCol_SeparatorActive] = ImVec4(0.00f, 0.90f, 0.78f, 1.00f);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410 core");
}

void DebugUI::shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void DebugUI::render(float dt,
                     std::vector<std::shared_ptr<Light>>& lights,
                     std::vector<std::shared_ptr<Drawable>>& objects,
                     ShadowMap& shadowMap,
                     Camera& camera,
                     PostProcessor& postProcessor)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();

    // Single docked-style panel on the left
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(310, 680), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(0.88f);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar;
    ImGui::Begin("TinyGameEngine  ·  Debug", nullptr, flags);

    if (ImGui::BeginTabBar("MainTabs"))
    {
        if (ImGui::BeginTabItem("Performance"))
        {
            drawPerformancePanel(dt);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lights"))
        {
            drawLightsPanel(lights);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Scene"))
        {
            drawScenePanel(objects, camera);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Shadow"))
        {
            drawShadowPanel(shadowMap);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Post Process"))
        {
            drawPostProcessPanel(postProcessor);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void DebugUI::drawPerformancePanel(float dt)
{
    float instFps = dt > 0.0f ? 1.0f / dt : 0.0f;
    frameTimes_[frameIndex_] = dt * 1000.0f;
    fpsSamples_[frameIndex_] = instFps;
    frameIndex_ = (frameIndex_ + 1) % FPS_SAMPLES;

    float sum = 0.0f;
    for (float t : frameTimes_)
        sum += t;
    float avgMs = sum / FPS_SAMPLES;
    float avgFps = avgMs > 0.0f ? 1000.0f / avgMs : 0.0f;

    ImGui::Text("FPS (avg):   %.1f", avgFps);
    ImGui::Text("FPS (inst):  %.1f", instFps);
    ImGui::Text("Frame time:  %.3f ms", dt * 1000.0f);
    ImGui::Spacing();
    char overlay[32];
    snprintf(overlay, sizeof(overlay), "avg %.1f", avgFps);
    ImGui::PlotLines("##fps", fpsSamples_.data(), FPS_SAMPLES, frameIndex_, overlay, 0.0f, 200.0f, ImVec2(0, 70));
}

void DebugUI::drawLightsPanel(std::vector<std::shared_ptr<Light>>& lights)
{
    if (lights.empty())
    {
        ImGui::TextDisabled("No lights in the scene.");
        return;
    }

    for (int i = 0; i < static_cast<int>(lights.size()); ++i)
    {
        auto& lightPtr = lights[i];
        if (!lightPtr)
            continue;

        // Detect light type for the header label
        std::string label;
        bool isDir = dynamic_cast<DirectionalLight*>(lightPtr.get()) != nullptr;
        bool isPoint = dynamic_cast<PointLight*>(lightPtr.get()) != nullptr;
        if (isDir)
            label = "Directional Light ##" + std::to_string(i);
        else if (isPoint)
            label = "Point Light ##" + std::to_string(i);
        else
            label = "Light ##" + std::to_string(i);

        ImGui::PushID(i);
        if (ImGui::CollapsingHeader(label.c_str()))
        {
            // ── Colour channels ───────────────────────────────────────
            ImGui::SeparatorText("Color");
            ImGui::ColorEdit3("Ambient", &lightPtr->ambient.x);
            ImGui::ColorEdit3("Diffuse", &lightPtr->diffuse.x);
            ImGui::ColorEdit3("Specular", &lightPtr->specular.x);

            // ── Type-specific properties ──────────────────────────────
            if (auto* dl = dynamic_cast<DirectionalLight*>(lightPtr.get()))
            {
                ImGui::SeparatorText("Direction");
                ImGui::SliderFloat3("Direction", &dl->direction.x, -1.0f, 1.0f);
            }
            else if (auto* pl = dynamic_cast<PointLight*>(lightPtr.get()))
            {
                ImGui::SeparatorText("Position");
                ImGui::DragFloat3("Position", &pl->position.x, 0.1f);

                ImGui::SeparatorText("Attenuation");
                ImGui::SliderFloat("Constant", &pl->constant, 0.01f, 2.0f);
                ImGui::SliderFloat("Linear", &pl->linear, 0.0f, 1.0f);
                ImGui::SliderFloat("Quadratic", &pl->quadratic, 0.0f, 0.5f);
            }
        }
        ImGui::PopID();
    }
}

void DebugUI::drawScenePanel(std::vector<std::shared_ptr<Drawable>>& objects, Camera& camera)
{
    if (objects.empty())
    {
        ImGui::TextDisabled("No objects in the scene.");
        return;
    }

    // Left child: selectable list
    const float listWidth = 120.0f;
    ImGui::BeginChild("##obj_list", ImVec2(listWidth, 0), ImGuiChildFlags_Borders);
    for (int i = 0; i < static_cast<int>(objects.size()); ++i)
    {
        std::string entry = "Object " + std::to_string(i);
        if (ImGui::Selectable(entry.c_str(), selectedObject_ == i))
            selectedObject_ = i;
    }
    ImGui::EndChild();

    // Right child: inspector for the selected object
    ImGui::SameLine();
    ImGui::BeginChild("##obj_inspector", ImVec2(0, 0), ImGuiChildFlags_None);

    if (selectedObject_ >= 0 && selectedObject_ < static_cast<int>(objects.size()))
    {
        auto& obj = objects[selectedObject_];
        if (obj)
        {
            ImGui::SeparatorText("Transform");
            ImGui::DragFloat3("Position", &obj->position.x, 0.05f);

            // rotation stored as Euler radians – display in degrees for readability
            glm::vec3 rotDeg = glm::degrees(obj->rotation);
            if (ImGui::DragFloat3("Rotation", &rotDeg.x, 0.5f, -360.0f, 360.0f))
                obj->rotation = glm::radians(rotDeg);

            ImGui::DragFloat3("Scale", &obj->scale.x, 0.01f, 0.001f, 100.0f);

            // ── ImGuizmo ──────────────────────────────────────────────────
            static ImGuizmo::OPERATION currentGizmoOperation = ImGuizmo::TRANSLATE;
            static ImGuizmo::MODE currentGizmoMode = ImGuizmo::WORLD;

            ImGui::SeparatorText("Gizmo");
            if (ImGui::RadioButton("Translate", currentGizmoOperation == ImGuizmo::TRANSLATE))
                currentGizmoOperation = ImGuizmo::TRANSLATE;
            ImGui::SameLine();
            if (ImGui::RadioButton("Rotate", currentGizmoOperation == ImGuizmo::ROTATE))
                currentGizmoOperation = ImGuizmo::ROTATE;
            ImGui::SameLine();
            if (ImGui::RadioButton("Scale", currentGizmoOperation == ImGuizmo::SCALE))
                currentGizmoOperation = ImGuizmo::SCALE;

            if (currentGizmoOperation != ImGuizmo::SCALE)
            {
                if (ImGui::RadioButton("Local", currentGizmoMode == ImGuizmo::LOCAL))
                    currentGizmoMode = ImGuizmo::LOCAL;
                ImGui::SameLine();
                if (ImGui::RadioButton("World", currentGizmoMode == ImGuizmo::WORLD))
                    currentGizmoMode = ImGuizmo::WORLD;
            }

            ImGuiIO& io = ImGui::GetIO();
            ImGuizmo::SetRect(0, 0, io.DisplaySize.x, io.DisplaySize.y);

            glm::mat4 cameraView = camera.getViewMatrix();
            float aspect = io.DisplaySize.x / io.DisplaySize.y;
            glm::mat4 cameraProjection = glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);

            glm::mat4 modelMat = obj->modelMatrix();

            ImGuizmo::Manipulate(glm::value_ptr(cameraView),
                                 glm::value_ptr(cameraProjection),
                                 currentGizmoOperation,
                                 currentGizmoMode,
                                 glm::value_ptr(modelMat));

            if (ImGuizmo::IsUsing())
            {
                glm::vec3 translation;
                glm::vec3 rotation;
                glm::vec3 scale;
                ImGuizmo::DecomposeMatrixToComponents(glm::value_ptr(modelMat),
                                                      glm::value_ptr(translation),
                                                      glm::value_ptr(rotation),
                                                      glm::value_ptr(scale));
                obj->position = translation;
                obj->rotation = glm::radians(rotation);
                obj->scale = scale;
            }
        }
    }
    else
    {
        ImGui::TextDisabled("Select an object.");
    }

    ImGui::EndChild();
}

void DebugUI::drawShadowPanel(ShadowMap& shadowMap)
{
    ImGui::Text("Resolution:  %d x %d", ShadowMap::SHADOW_WIDTH, ShadowMap::SHADOW_HEIGHT);

    ImGui::Spacing();
    ImGui::SeparatorText("Shadow Mode");
    ImGui::Checkbox("Use PCSS", &shadowMap.usePCSS());
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Toggle between classic 3x3 PCF and\n"
                          "Percentage-Closer Soft Shadows (PCSS).");

    ImGui::BeginDisabled(!shadowMap.usePCSS());
    ImGui::SliderFloat("Light Size", &shadowMap.lightSize(), 0.0f, 20.0f, "%.1f");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("Virtual light size for penumbra estimation.\n"
                          "Larger values produce softer, wider penumbras.\n"
                          "(Only used when PCSS is enabled)");
    ImGui::EndDisabled();

    ImGui::Spacing();

    float panelW = ImGui::GetContentRegionAvail().x;
    ImTextureID texId = static_cast<ImTextureID>(shadowMap.depthTexture());
    ImGui::Image(texId, ImVec2(panelW, panelW), ImVec2(0, 1), ImVec2(1, 0));
}

void DebugUI::drawPostProcessPanel(PostProcessor& postProcessor)
{
    ImGui::SeparatorText("Bloom Options");
    ImGui::Checkbox("Enabled", &postProcessor.enabled());

    ImGui::BeginDisabled(!postProcessor.enabled());
    ImGui::SliderFloat("Threshold", &postProcessor.threshold(), 0.0f, 5.0f, "%.2f");
    ImGui::SliderInt("Iterations", &postProcessor.iterations(), 0, 20);
    ImGui::SliderFloat("Strength", &postProcessor.strength(), 0.0f, 5.0f, "%.2f");
    ImGui::EndDisabled();
}
