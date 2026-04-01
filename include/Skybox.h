#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "Shader.h"

// ── Skybox ─────────────────────────────────────────────────────────────────
// Renders a cube-mapped skybox.  Must be drawn LAST in the scene pass
// (or with depth write disabled) so it fills only empty pixels.
//
// Cubemap face order expected (GL convention):
//   0 = +X (right)   1 = -X (left)
//   2 = +Y (top)     3 = -Y (bottom)
//   4 = +Z (front)   5 = -Z (back)
class Skybox
{
  public:
    // faces: 6 file paths in GL cubemap face order (+X,-X,+Y,-Y,+Z,-Z)
    explicit Skybox(const std::vector<std::string>& faces);
    ~Skybox();

    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    // Draw the skybox.  Pass the view matrix WITHOUT translation (strip the
    // translation column) and the normal projection matrix.
    void draw(const glm::mat4& view, const glm::mat4& projection) const;

    GLuint cubemapID() const { return cubemapID_; }

  private:
    GLuint cubemapID_ = 0;
    GLuint vao_       = 0;
    GLuint vbo_       = 0;
    Shader shader_;

    void initGeometry();
    static GLuint loadCubemap(const std::vector<std::string>& faces);
};
