#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

class Light; // forward declaration

// Context passed from World to every Drawable at render time.
struct RenderContext {
  glm::mat4 view;
  glm::mat4 projection;
  glm::vec3 viewPos;
  const std::vector<std::shared_ptr<Light>>& lights;
};

class Drawable {
public:
  glm::vec3 position{0.0f};
  glm::vec3 rotation{0.0f}; // Euler angles (radians)
  glm::vec3 scale{1.0f};

  virtual ~Drawable() = default;
  virtual void update(float dt) {}
  virtual void draw(const RenderContext& ctx) const = 0;

  // Compute model matrix from position / rotation / scale.
  glm::mat4 modelMatrix() const;
};
