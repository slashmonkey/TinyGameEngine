#pragma once

#include <glad/glad.h>
#include <string>

struct Texture
{
    unsigned int id;
    std::string type; // e.g. "texture_diffuse"
    std::string path; // path used for dedup
};

// Load a texture from disk (uses stb_image). Returns 0 on failure.
unsigned int loadTextureFromFile(const std::string& path);
