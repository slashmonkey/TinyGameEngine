#include "Camera.h"

#include <algorithm>

// ═══════════════════════════════════════════════════════════════
// Constructors
// ═══════════════════════════════════════════════════════════════

Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(CameraDefaults::SPEED),
      MouseSensitivity(CameraDefaults::SENSITIVITY), Zoom(CameraDefaults::ZOOM),
      Position(position), WorldUp(up), Yaw(yaw), Pitch(pitch) {
  updateCameraVectors();
}

Camera::Camera(float posX, float posY, float posZ, float upX, float upY,
               float upZ, float yaw, float pitch)
    : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(CameraDefaults::SPEED),
      MouseSensitivity(CameraDefaults::SENSITIVITY), Zoom(CameraDefaults::ZOOM),
      Position(glm::vec3(posX, posY, posZ)), WorldUp(glm::vec3(upX, upY, upZ)),
      Yaw(yaw), Pitch(pitch) {
  updateCameraVectors();
}

// ═══════════════════════════════════════════════════════════════
// View matrix
// ═══════════════════════════════════════════════════════════════

glm::mat4 Camera::getViewMatrix() const {
  return glm::lookAt(Position, Position + Front, Up);
}

// ═══════════════════════════════════════════════════════════════
// Input processing
// ═══════════════════════════════════════════════════════════════

void Camera::processKeyboard(CameraMovement direction, float deltaTime) {
  float velocity = MovementSpeed * deltaTime;

  switch (direction) {
  case FORWARD:
    Position += Front * velocity;
    break;
  case BACKWARD:
    Position -= Front * velocity;
    break;
  case LEFT:
    Position -= Right * velocity;
    break;
  case RIGHT:
    Position += Right * velocity;
    break;
  case UP:
    Position += WorldUp * velocity;
    break;
  case DOWN:
    Position -= WorldUp * velocity;
    break;
  }
}

void Camera::processMouseMovement(float xOffset, float yOffset,
                                  bool constrainPitch) {
  xOffset *= MouseSensitivity;
  yOffset *= MouseSensitivity;

  Yaw += xOffset;
  Pitch += yOffset;

  // Prevent flipping at the poles
  if (constrainPitch) {
    Pitch = std::clamp(Pitch, -89.0f, 89.0f);
  }

  updateCameraVectors();
}

void Camera::processMouseScroll(float yOffset) {
  Zoom -= yOffset;
  Zoom = std::clamp(Zoom, 1.0f, 45.0f);
}

// ═══════════════════════════════════════════════════════════════
// Internal
// ═══════════════════════════════════════════════════════════════

void Camera::updateCameraVectors() {
  glm::vec3 front;
  front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
  front.y = sin(glm::radians(Pitch));
  front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));

  Front = glm::normalize(front);
  Right = glm::normalize(glm::cross(Front, WorldUp));
  Up = glm::normalize(glm::cross(Right, Front));
}
