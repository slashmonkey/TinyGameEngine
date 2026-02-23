#include "Mesh.h"

Mesh::Mesh(const float* data, GLsizeiptr size, GLsizei vertexCount, const std::vector<VertexAttrib>& attribs)
    : vbo(data, size), vertexCount(vertexCount) {
  vao.bind();
  for (const auto& a : attribs)
    vao.linkAttrib(vbo, a.layout, a.count, a.type, a.stride, a.offset);
  vao.unbind();
}

void Mesh::draw(GLenum mode) const {
  vao.bind();
  glDrawArrays(mode, 0, vertexCount);
}
