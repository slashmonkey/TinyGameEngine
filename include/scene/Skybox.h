#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "render/Shader.h"

// ── Skybox + IBL ────────────────────────────────────────────────────────────
// Renders a cube-mapped skybox and bakes three IBL maps at construction time:
//
//   irradianceMap()   – 32×32 diffuse convolution  (samplerCube)
//   prefilteredMap()  – 128×128 × 5 mips specular  (samplerCube)
//   brdfLUT()         – 512×512 split-sum table     (sampler2D)
//
// Cubemap face order (GL convention):
//   0 = +X   1 = -X   2 = +Y   3 = -Y   4 = +Z   5 = -Z
class Skybox
{
  public:
    // faces: 6 file paths in GL cubemap face order (+X,-X,+Y,-Y,+Z,-Z)
    explicit Skybox(const std::vector<std::string>& faces);
    ~Skybox();

    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    // Strip translation from view before calling (glm::mat4(glm::mat3(view))).
    void draw(const glm::mat4& view, const glm::mat4& projection) const;

    GLuint cubemapID() const
    {
        return cubemapID_;
    }
    GLuint irradianceMap() const
    {
        return irradianceMap_;
    }
    GLuint prefilteredMap() const
    {
        return prefilteredMap_;
    }
    GLuint brdfLUT() const
    {
        return brdfLUT_;
    }

  private:
    GLuint cubemapID_ = 0;

    GLuint irradianceMap_ = 0;
    GLuint prefilteredMap_ = 0;
    GLuint brdfLUT_ = 0;

    GLuint vao_ = 0;
    GLuint vbo_ = 0;

    Shader skyboxShader_;

    void initGeometry();
    void bakeIBL();

    static GLuint loadCubemap(const std::vector<std::string>& faces);
    static void renderCube(GLuint vao);
    static void createCubeVAO(GLuint& vao, GLuint& vbo);
    static void createQuadVAO(GLuint& vao, GLuint& vbo);
};
