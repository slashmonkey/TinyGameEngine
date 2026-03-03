#include "World.h"
#include <algorithm>

void World::addObject(std::shared_ptr<Drawable> obj) { objects.push_back(std::move(obj)); }

void World::removeObject(const std::shared_ptr<Drawable>& obj) {
  objects.erase(std::remove(objects.begin(), objects.end(), obj), objects.end());
}

void World::addLight(std::shared_ptr<Light> light) { lights.push_back(std::move(light)); }

void World::removeLight(const std::shared_ptr<Light>& light) {
  lights.erase(std::remove(lights.begin(), lights.end(), light), lights.end());
}

void World::draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos) const {
  RenderContext ctx{view, projection, viewPos, lights};
  for (const auto& obj : objects) {
    obj->draw(ctx);
  }
}
