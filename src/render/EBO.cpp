#include "render/EBO.h"

EBO::EBO(const unsigned int* indices, GLsizeiptr size)
{
    glGenBuffers(1, &ID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);
}

EBO::~EBO()
{
    if (ID != 0)
        glDeleteBuffers(1, &ID);
}

EBO::EBO(EBO&& other) noexcept
    : ID(other.ID)
{
    other.ID = 0;
}

EBO& EBO::operator=(EBO&& other) noexcept
{
    if (this != &other)
    {
        if (ID != 0)
            glDeleteBuffers(1, &ID);
        ID = other.ID;
        other.ID = 0;
    }
    return *this;
}

void EBO::bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}

void EBO::unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
