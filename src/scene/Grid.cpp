#include "scene/Grid.h"

#include <glm/gtc/matrix_transform.hpp>
#include <vector>

#include "core/ResourceManager.h"

// Helper struct to hold data needed for Mesh creation
struct MeshData
{
    std::vector<float> data;
    GLsizei vertexCount;
    std::vector<VertexAttrib> layout;
};

static MeshData buildGridMeshData(int halfSize, float step)
{
    const int verts = (halfSize * 2 + 1) * 2 * 2;

    std::vector<float> data;
    data.reserve(verts * 6);

    for (int i = -halfSize; i <= halfSize; ++i)
    {
        float t = static_cast<float>(i) * step;
        float grey = (i == 0) ? 0.55f : 0.30f;
        float ext = halfSize * step;

        data.insert(data.end(), {t, 0.0f, -ext, grey, grey, grey});
        data.insert(data.end(), {t, 0.0f, ext, grey, grey, grey});

        data.insert(data.end(), {-ext, 0.0f, t, grey, grey, grey});
        data.insert(data.end(), {ext, 0.0f, t, grey, grey, grey});
    }

    std::vector<VertexAttrib> layout = {
        {0, 3, GL_FLOAT, 6 * sizeof(float), (void*) 0},
        {1, 3, GL_FLOAT, 6 * sizeof(float), (void*) (3 * sizeof(float))},
    };

    return {data, verts, layout};
}

Grid::Grid(int halfSize, float step)
{
    ResourceManager& rm = ResourceManager::getInstance();
    shader = rm.loadShader("default", "shaders/default.vert", "shaders/default.frag");

    std::string meshName = "grid_" + std::to_string(halfSize) + "_" + std::to_string(static_cast<int>(step * 100));
    mesh = rm.getMesh(meshName);

    if (!mesh)
    {
        MeshData md = buildGridMeshData(halfSize, step);
        mesh = rm.loadMesh(meshName, md.data.data(), md.data.size() * sizeof(float), md.vertexCount, md.layout);
    }
}

void Grid::draw(const RenderContext& ctx) const
{
    shader->use();
    shader->setMat4("model", modelMatrix());
    shader->setMat4("view", ctx.view);
    shader->setMat4("projection", ctx.projection);
    shader->setFloat("bloomThreshold", ctx.bloomThreshold);
    mesh->draw(GL_LINES);
}
