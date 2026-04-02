#pragma once

#include <glad/glad.h>

#include "render/VBO.h"

class VAO
{
  public:
    unsigned int ID;

    VAO();
    ~VAO();

    VAO(const VAO&) = delete;
    VAO& operator=(const VAO&) = delete;

    VAO(VAO&& other) noexcept;
    VAO& operator=(VAO&& other) noexcept;

    void linkAttrib(const VBO& vbo, GLuint layout, GLint count, GLenum type, GLsizei stride, const void* offset) const;

    void bind() const;
    void unbind() const;
};
