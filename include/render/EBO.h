#pragma once

#include <glad/glad.h>

class EBO
{
  public:
    unsigned int ID;

    EBO(const unsigned int* indices, GLsizeiptr size);
    ~EBO();

    EBO(const EBO&) = delete;
    EBO& operator=(const EBO&) = delete;

    EBO(EBO&& other) noexcept;
    EBO& operator=(EBO&& other) noexcept;

    void bind() const;
    void unbind() const;
};
