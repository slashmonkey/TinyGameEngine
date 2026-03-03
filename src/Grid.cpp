#include "Grid.h"
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

static Mesh buildGridMesh(int halfSize, float step, int& outVertCount) {
  const int verts = (halfSize * 2 + 1) * 2 * 2;
  outVertCount = verts;

  std::vector<float> data;
  data.reserve(verts * 6);

  for (int i = -halfSize; i <= halfSize; ++i) {
    float t = static_cast<float>(i) * step;
    float grey = (i == 0) ? 0.55f : 0.30f;
    float ext = halfSize * step;

    data.insert(data.end(), {t, 0.0f, -ext, grey, grey, grey});
    data.insert(data.end(), {t, 0.0f, ext, grey, grey, grey});

    data.insert(data.end(), {-ext, 0.0f, t, grey, grey, grey});
    data.insert(data.end(), {ext, 0.0f, t, grey, grey, grey});
  }

  std::vector<VertexAttrib> layout = {
      {0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0},
      {1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float))},
  };

  return Mesh(data.data(), data.size() * sizeof(float), verts, layout);
}

Grid::Grid(int halfSize, float step)
    : mesh(buildGridMesh(halfSize, step, vertCount)), shader("shaders/default.vert", "shaders/default.frag") {}

void Grid::draw(const RenderContext& ctx) const {
  shader.use();
  shader.setMat4("model", modelMatrix());
  shader.setMat4("view", ctx.view);
  shader.setMat4("projection", ctx.projection);
  mesh.draw(GL_LINES);
}
