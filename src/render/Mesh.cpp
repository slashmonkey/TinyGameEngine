#include "render/Mesh.h"

#include <string>

#include "render/Shader.h"

// ── Legacy constructor (raw float data, no textures) ──────────────
Mesh::Mesh(const float* data, GLsizeiptr size, GLsizei vertexCount_, const std::vector<VertexAttrib>& attribs)
    : vbo(data, size)
    , vertexCount(vertexCount_)
    , indexCount(0)
{
    vao.bind();
    for (const auto& a : attribs)
        vao.linkAttrib(vbo, a.layout, a.count, a.type, a.stride, a.offset);
    vao.unbind();
}

// ── Indexed mesh constructor ──────────────────────────────────────
Mesh::Mesh(const std::vector<Vertex>& vertices,
           const std::vector<unsigned int>& indices,
           const std::vector<Texture>& textures_)
    : vbo(vertices.data(), vertices.size() * sizeof(Vertex))
    , textures(textures_)
    , vertexCount(static_cast<GLsizei>(vertices.size()))
    , indexCount(static_cast<GLsizei>(indices.size()))
{
    vao.bind();
    vbo.bind();

    if (!indices.empty())
    {
        ebo = std::make_unique<EBO>(indices.data(), indices.size() * sizeof(unsigned int));
    }

    // Vertex layout (must match model.vert):
    //  location 0 = Position (vec3)
    //  location 1 = Normal   (vec3)
    //  location 2 = TexCoords(vec2)
    //  location 3 = Color    (vec3)
    vao.linkAttrib(vbo, 0, 3, GL_FLOAT, sizeof(Vertex), (void*) offsetof(Vertex, Position));
    vao.linkAttrib(vbo, 1, 3, GL_FLOAT, sizeof(Vertex), (void*) offsetof(Vertex, Normal));
    vao.linkAttrib(vbo, 2, 2, GL_FLOAT, sizeof(Vertex), (void*) offsetof(Vertex, TexCoords));
    vao.linkAttrib(vbo, 3, 3, GL_FLOAT, sizeof(Vertex), (void*) offsetof(Vertex, Color));

    vao.unbind();
}

// ── Raw draw (no texture binding) ────────────────────────────────
void Mesh::draw(GLenum mode) const
{
    vao.bind();
    if (ebo)
    {
        ebo->bind();
        glDrawElements(mode, indexCount, GL_UNSIGNED_INT, 0);
    }
    else
    {
        glDrawArrays(mode, 0, vertexCount);
    }
}

// ── Texture-aware draw ────────────────────────────────────────────
void Mesh::draw(const Shader& shader) const
{
    unsigned int diffNr = 0, specNr = 0;

    for (unsigned int i = 0; i < textures.size(); i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);

        std::string uniformName;
        if (textures[i].type == "texture_diffuse")
            uniformName = "texture_diffuse" + std::to_string(++diffNr);
        else if (textures[i].type == "texture_specular")
            uniformName = "texture_specular" + std::to_string(++specNr);
        else
            uniformName = textures[i].type;

        shader.setInt(uniformName.c_str(), static_cast<int>(i));
        glBindTexture(GL_TEXTURE_2D, textures[i].id);
    }

    shader.setBool("hasTexture", !textures.empty());

    vao.bind();
    if (ebo)
    {
        ebo->bind();
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    }
    else
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }

    glActiveTexture(GL_TEXTURE0);
}
