#pragma once

#include "VAO.h"
#include "VBO.h"
#include <glad/glad.h>
#include <vector>

struct VertexAttrib {
  GLuint layout;
  GLint count;
  GLenum type;
  GLsizei stride;
  const void* offset;
};

class Mesh {
public:
  VAO vao;
  VBO vbo;
  GLsizei vertexCount;

  Mesh(const float* data, GLsizeiptr size, GLsizei vertexCount, const std::vector<VertexAttrib>& attribs);

  Mesh(const Mesh&) = delete;
  Mesh& operator=(const Mesh&) = delete;

  Mesh(Mesh&&) = default;
  Mesh& operator=(Mesh&&) = default;

  void draw(GLenum mode) const;
};
