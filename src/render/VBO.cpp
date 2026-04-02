#include "render/VBO.h"

VBO::VBO(const void* data, GLsizeiptr size, GLenum usage)
{
    glGenBuffers(1, &ID);
    glBindBuffer(GL_ARRAY_BUFFER, ID);
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

VBO::~VBO()
{
    if (ID != 0)
        glDeleteBuffers(1, &ID);
}

VBO::VBO(VBO&& other) noexcept
    : ID(other.ID)
{
    other.ID = 0;
}

VBO& VBO::operator=(VBO&& other) noexcept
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

void VBO::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, ID);
}

void VBO::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
