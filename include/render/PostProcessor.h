#pragma once

#include <glad/glad.h>

#include "render/Shader.h"

// ── PostProcessor ──────────────────────────────────────────────────────────
// Implements a two-pass Gaussian bloom + tone-mapping pipeline.
//
// Render flow (each frame):
//   1. bind()        – redirect scene draw calls into the HDR MRT framebuffer
//   2. [draw scene]
//   3. render()      – extract bright pixels, ping-pong blur, composite onto
//                      the default framebuffer with Reinhard tone-mapping.
//
// Texture unit layout (reserved by this class):
//   Unit 10 – scene HDR colour
//   Unit 11 – bright-pass extract
//   Unit 12 – ping buffer  (used internally during blur)
//   Unit 13 – pong buffer  (used internally during blur)
class PostProcessor
{
  public:
    // bloomThreshold: luminance above which a pixel contributes to the bloom
    // blurIterations: number of ping-pong blur passes (higher = wider glow)
    // bloomStrength  : how much the blurred bright image is added back
    explicit PostProcessor(int width,
                           int height,
                           float bloomThreshold = 1.0f,
                           int blurIterations = 10,
                           float bloomStrength = 0.8f);
    ~PostProcessor();

    PostProcessor(const PostProcessor&) = delete;
    PostProcessor& operator=(const PostProcessor&) = delete;

    // Call before drawing the scene.
    void bind();

    // Call after drawing the scene; composites result onto the screen.
    void render();

    // Runtime tweaks (accessible from DebugUI)
    float& threshold()
    {
        return bloomThreshold_;
    }
    int& iterations()
    {
        return blurIterations_;
    }
    float& strength()
    {
        return bloomStrength_;
    }
    bool& enabled()
    {
        return enabled_;
    }

    // Resize (called on window resize)
    void resize(int width, int height);

    int width() const
    {
        return width_;
    }
    int height() const
    {
        return height_;
    }

  private:
    void initHDRFBO(int width, int height);
    void initBlurFBOs(int width, int height);
    void initQuad();
    void cleanup();

    // ── HDR MRT framebuffer ──────────────────────────────────────────
    GLuint hdrFBO_ = 0;
    GLuint hdrColorTex_ = 0; // attachment 0 – full scene HDR
    GLuint hdrBrightTex_ = 0; // attachment 1 – bright pixels (pre-blur)
    GLuint hdrDepthRBO_ = 0; // renderbuffer for depth

    // ── Ping-pong blur FBOs ──────────────────────────────────────────
    GLuint blurFBO_[2] = {0, 0};
    GLuint blurTex_[2] = {0, 0};

    // ── Full-screen quad ─────────────────────────────────────────────
    GLuint quadVAO_ = 0;
    GLuint quadVBO_ = 0;

    // ── Shaders ──────────────────────────────────────────────────────
    Shader blurShader_;
    Shader compositeShader_;

    // ── Config ───────────────────────────────────────────────────────
    int width_ = 0;
    int height_ = 0;
    float bloomThreshold_ = 1.0f;
    int blurIterations_ = 10;
    float bloomStrength_ = 0.8f;
    bool enabled_ = true;
};
