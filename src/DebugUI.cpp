#include "DebugUI.h"

// --- ImGui core ---
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

// --- Engine headers ---
#include <GLFW/glfw3.h>

#include "Camera.h"
#include "Drawable.h"
#include "Light.h"
#include "ShadowMap.h"

// ── Init / Shutdown ──────────────────────────────────────────────────────────

void DebugUI::init(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // ── Dark theme with custom accent colours ────────────────────────
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();

    // Rounded corners + tighter padding for a modern look
    style.WindowRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 5.0f;
    style.ScrollbarRounding = 5.0f;
    style.FramePadding = ImVec2(6, 4);
    style.ItemSpacing = ImVec2(8, 5);
    style.WindowPadding = ImVec2(10, 10);
    style.WindowBorderSize = 0.0f;

    // Accent: vibrant teal/cyan (#00BFA5-ish)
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

    ImGui_ImplGlfw_InitForOpenGL(window, /*install_callbacks=*/true);
    ImGui_ImplOpenGL3_Init("#version 410 core");
}

void DebugUI::shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

// ── Per-frame render ─────────────────────────────────────────────────────────

void DebugUI::render(float dt,
                     std::vector<std::shared_ptr<Light>>& lights,
                     std::vector<std::shared_ptr<Drawable>>& objects,
                     ShadowMap& shadowMap,
                     Camera& camera)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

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
            drawScenePanel(objects);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Shadow"))
        {
            drawShadowPanel(shadowMap);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Camera"))
        {
            drawCameraPanel(camera);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// ── Performance tab ──────────────────────────────────────────────────────────

void DebugUI::drawPerformancePanel(float dt)
{
    // TODO
}

// ── Lights tab ───────────────────────────────────────────────────────────────

void DebugUI::drawLightsPanel(std::vector<std::shared_ptr<Light>>& lights)
{
    // TODO
}

// ── Scene tab ────────────────────────────────────────────────────────────────

void DebugUI::drawScenePanel(std::vector<std::shared_ptr<Drawable>>& objects)
{
    // TODO
}

// ── Shadow tab ───────────────────────────────────────────────────────────────

void DebugUI::drawShadowPanel(ShadowMap& shadowMap)
{
    // TODO
}

// ── Camera tab ───────────────────────────────────────────────────────────────

void DebugUI::drawCameraPanel(Camera& camera)
{
    // TODO
}
