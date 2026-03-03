#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "Drawable.h"
#include "Light.h"

class World {
public:
  // ── Object management ───────────────────────────────────────────
  void addObject(std::shared_ptr<Drawable> obj);
  void removeObject(const std::shared_ptr<Drawable>& obj);

  // ── Light management ────────────────────────────────────────────
  void addLight(std::shared_ptr<Light> light);
  void removeLight(const std::shared_ptr<Light>& light);

  const std::vector<std::shared_ptr<Light>>& getLights() const { return lights; }

  // ── Render ──────────────────────────────────────────────────────
  void draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos) const;

private:
  std::vector<std::shared_ptr<Drawable>> objects;
  std::vector<std::shared_ptr<Light>> lights;
};
