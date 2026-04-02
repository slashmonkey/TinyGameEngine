#include "render/VAO.h"

VAO::VAO()
{
    glGenVertexArrays(1, &ID);
}

VAO::~VAO()
{
    if (ID != 0)
        glDeleteVertexArrays(1, &ID);
}

VAO::VAO(VAO&& other) noexcept
    : ID(other.ID)
{
    other.ID = 0;
}

VAO& VAO::operator=(VAO&& other) noexcept
{
    if (this != &other)
    {
        if (ID != 0)
            glDeleteVertexArrays(1, &ID);
        ID = other.ID;
        other.ID = 0;
    }
    return *this;
}

void VAO::linkAttrib(const VBO& vbo, GLuint layout, GLint count, GLenum type, GLsizei stride, const void* offset) const
{
    vbo.bind();
    glVertexAttribPointer(layout, count, type, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(layout);
}

void VAO::bind() const
{
    glBindVertexArray(ID);
}

void VAO::unbind() const
{
    glBindVertexArray(0);
}
