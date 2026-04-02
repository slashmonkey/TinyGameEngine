#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <memory>

#include "render/Shader.h"

class Drawable;

class ShadowMap
{
  public:
    static constexpr int SHADOW_WIDTH = 2048;
    static constexpr int SHADOW_HEIGHT = 2048;
    // OpenGL texture unit this shadow map always occupies.
    // High enough to never collide with mesh diffuse/specular textures (0–7).
    static constexpr int TEXTURE_UNIT = 8;

    ShadowMap();
    ~ShadowMap();

    ShadowMap(const ShadowMap&) = delete;
    ShadowMap& operator=(const ShadowMap&) = delete;

    // ── Shadow pass ────────────────────────────────────────────────
    // Binds the depth FBO and clears it.  You must then draw all
    // shadow-casting objects using the depth shader returned below.
    void beginDepthPass(const glm::mat4& lightSpaceMatrix);
    void endDepthPass();

    // Draw a single drawable into the depth map (shadow pass only).
    void drawDepth(const Drawable& obj) const;

    // ── Scene pass ─────────────────────────────────────────────────
    // Bind the depth texture to TEXTURE_UNIT.
    void bindToUnit() const;

    GLuint depthTexture() const
    {
        return depthTex_;
    }
    const Shader& depthShader() const
    {
        return *shader_;
    }
    const glm::mat4& lightSpaceMatrix() const
    {
        return lightSpaceMat_;
    }

    // PCSS: virtual light size for penumbra estimation
    float& lightSize()
    {
        return lightSize_;
    }
    float lightSize() const
    {
        return lightSize_;
    }

    bool& usePCSS()
    {
        return usePCSS_;
    }
    bool usePCSS() const
    {
        return usePCSS_;
    }

  private:
    GLuint fbo_ = 0;
    GLuint depthTex_ = 0;

    glm::mat4 lightSpaceMat_{1.0f};
    std::shared_ptr<Shader> shader_;
    float lightSize_ = 40.0f;
    bool usePCSS_ = true;
};
