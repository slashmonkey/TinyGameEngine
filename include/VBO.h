#pragma once

#include <glad/glad.h>

class VBO
{
  public:
    unsigned int ID;

    VBO(const void* data, GLsizeiptr size, GLenum usage = GL_STATIC_DRAW);
    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

    void bind() const;
    void unbind() const;
};
