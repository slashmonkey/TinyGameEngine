#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Movement directions (abstracted away from window‐system specific input)
enum CameraMovement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

// Default camera values
namespace CameraDefaults {
constexpr float YAW = -90.0f;
constexpr float PITCH = 0.0f;
constexpr float SPEED = 5.0f;
constexpr float SENSITIVITY = 0.1f;
constexpr float ZOOM = 45.0f;
} // namespace CameraDefaults

class Camera {
public:
  // ── Camera attributes ───────────────────────────────────────
  glm::vec3 Position;
  glm::vec3 Front;
  glm::vec3 Up;
  glm::vec3 Right;
  glm::vec3 WorldUp;

  // ── Euler angles ────────────────────────────────────────────
  float Yaw;
  float Pitch;

  // ── Options ─────────────────────────────────────────────────
  float MovementSpeed;
  float MouseSensitivity;
  float Zoom;

  // ── Constructor (vectors) ───────────────────────────────────
  Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
         glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
         float yaw = CameraDefaults::YAW, float pitch = CameraDefaults::PITCH);

  // ── Constructor (scalars) ───────────────────────────────────
  Camera(float posX, float posY, float posZ, float upX, float upY, float upZ,
         float yaw, float pitch);

  // ── View matrix ─────────────────────────────────────────────
  glm::mat4 getViewMatrix() const;

  // ── Input processing ────────────────────────────────────────
  void processKeyboard(CameraMovement direction, float deltaTime);
  void processMouseMovement(float xOffset, float yOffset,
                            bool constrainPitch = true);
  void processMouseScroll(float yOffset);

private:
  // Re‐calculates Front, Right, Up from current Euler angles
  void updateCameraVectors();
};
