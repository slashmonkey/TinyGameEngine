#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <sstream>

// ═══════════════════════════════════════════════════════════════
// Construction
// ═══════════════════════════════════════════════════════════════

Shader::Shader(const char *vertexPath, const char *fragmentPath) {
  // ── 1. Read shader source from files ────────────────────────
  std::string vertexCode, fragmentCode;
  std::ifstream vShaderFile, fShaderFile;

  vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
  fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

  try {
    vShaderFile.open(vertexPath);
    fShaderFile.open(fragmentPath);

    std::stringstream vStream, fStream;
    vStream << vShaderFile.rdbuf();
    fStream << fShaderFile.rdbuf();

    vShaderFile.close();
    fShaderFile.close();

    vertexCode = vStream.str();
    fragmentCode = fStream.str();
  } catch (std::ifstream::failure &e) {
    std::cerr << "[Shader] ERROR: Could not read shader file\n"
              << "  vertex:   " << vertexPath << "\n"
              << "  fragment: " << fragmentPath << "\n"
              << "  what():   " << e.what() << std::endl;
  }

  const char *vShaderCode = vertexCode.c_str();
  const char *fShaderCode = fragmentCode.c_str();

  // ── 2. Compile shaders ──────────────────────────────────────
  unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex, 1, &vShaderCode, nullptr);
  glCompileShader(vertex);
  checkCompileErrors(vertex, "VERTEX");

  unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment, 1, &fShaderCode, nullptr);
  glCompileShader(fragment);
  checkCompileErrors(fragment, "FRAGMENT");

  // ── 3. Link program ─────────────────────────────────────────
  ID = glCreateProgram();
  glAttachShader(ID, vertex);
  glAttachShader(ID, fragment);
  glLinkProgram(ID);
  checkCompileErrors(ID, "PROGRAM");

  // Shaders are linked – no longer needed
  glDeleteShader(vertex);
  glDeleteShader(fragment);
}

Shader::~Shader() {
  if (ID != 0) {
    glDeleteProgram(ID);
  }
}

// ── Move semantics ──────────────────────────────────────────────

Shader::Shader(Shader &&other) noexcept : ID(other.ID) { other.ID = 0; }

Shader &Shader::operator=(Shader &&other) noexcept {
  if (this != &other) {
    if (ID != 0)
      glDeleteProgram(ID);
    ID = other.ID;
    other.ID = 0;
  }
  return *this;
}

// ═══════════════════════════════════════════════════════════════
// Usage
// ═══════════════════════════════════════════════════════════════

void Shader::use() const { glUseProgram(ID); }

// ═══════════════════════════════════════════════════════════════
// Uniform setters
// ═══════════════════════════════════════════════════════════════

void Shader::setBool(const std::string &name, bool value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), static_cast<int>(value));
}

void Shader::setInt(const std::string &name, int value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const {
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setVec3(const std::string &name, const glm::vec3 &value) const {
  glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1,
               glm::value_ptr(value));
}

void Shader::setVec3(const std::string &name, float x, float y, float z) const {
  glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
}

void Shader::setVec4(const std::string &name, const glm::vec4 &value) const {
  glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1,
               glm::value_ptr(value));
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const {
  glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE,
                     glm::value_ptr(mat));
}

// ═══════════════════════════════════════════════════════════════
// Error checking
// ═══════════════════════════════════════════════════════════════

void Shader::checkCompileErrors(unsigned int shader,
                                const std::string &type) const {
  int success;
  char infoLog[1024];

  if (type != "PROGRAM") {
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
      std::cerr << "[Shader] COMPILE ERROR (" << type << "):\n"
                << infoLog << "\n──────────────────────────────\n";
    }
  } else {
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
      std::cerr << "[Shader] LINK ERROR:\n"
                << infoLog << "\n──────────────────────────────\n";
    }
  }
}
