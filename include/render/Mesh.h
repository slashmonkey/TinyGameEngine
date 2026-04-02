#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "render/EBO.h"
#include "render/Texture.h"
#include "render/VAO.h"
#include "render/VBO.h"

class Shader;

struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec3 Color;
};

struct VertexAttrib
{
    GLuint layout;
    GLint count;
    GLenum type;
    GLsizei stride;
    const void* offset;
};

class Mesh
{
  public:
    VAO vao;
    VBO vbo;
    std::unique_ptr<EBO> ebo;
    std::vector<Texture> textures;
    GLsizei vertexCount;
    GLsizei indexCount;

    // Legacy constructor (used by cubes etc., raw float data)
    Mesh(const float* data, GLsizeiptr size, GLsizei vertexCount, const std::vector<VertexAttrib>& attribs);

    // Indexed mesh constructor (used by Model loader)
    Mesh(const std::vector<Vertex>& vertices,
         const std::vector<unsigned int>& indices,
         const std::vector<Texture>& textures = {});

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&&) = default;
    Mesh& operator=(Mesh&&) = default;

    // Raw draw (for internally-managed geometry like cubes; shader binding is done externally)
    void draw(GLenum mode) const;

    // Texture-aware draw: binds textures then draws
    void draw(const Shader& shader) const;
};
