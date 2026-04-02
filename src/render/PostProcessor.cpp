#include "render/PostProcessor.h"

#include <glad/glad.h>

#include <cstdio>

// ── Helpers ───────────────────────────────────────────────────────────────
// Full-screen quad in NDC (xy) + UV (zw)
static const float kQuadVerts[] = {
    // positions  // texCoords
    -1.0f,  1.0f, 0.0f, 1.0f,
    -1.0f, -1.0f, 0.0f, 0.0f,
     1.0f, -1.0f, 1.0f, 0.0f,

    -1.0f,  1.0f, 0.0f, 1.0f,
     1.0f, -1.0f, 1.0f, 0.0f,
     1.0f,  1.0f, 1.0f, 1.0f,
};

// ── Construction / Destruction ────────────────────────────────────────────
PostProcessor::PostProcessor(int   width,
                             int   height,
                             float bloomThreshold,
                             int   blurIterations,
                             float bloomStrength)
    : width_(width)
    , height_(height)
    , bloomThreshold_(bloomThreshold)
    , blurIterations_(blurIterations)
    , bloomStrength_(bloomStrength)
    , blurShader_("shaders/blur.vert", "shaders/blur.frag")
    , compositeShader_("shaders/post_process.vert", "shaders/post_process.frag")
{
    initHDRFBO(width, height);
    initBlurFBOs(width, height);
    initQuad();
}

PostProcessor::~PostProcessor()
{
    cleanup();
}

// ── Internal helpers ──────────────────────────────────────────────────────
void PostProcessor::initHDRFBO(int w, int h)
{
    glGenFramebuffers(1, &hdrFBO_);
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO_);

    // Attachment 0 – full-scene HDR colour
    glGenTextures(1, &hdrColorTex_);
    glBindTexture(GL_TEXTURE_2D, hdrColorTex_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, hdrColorTex_, 0);

    // Attachment 1 – bright-fragments only (used as bloom source)
    glGenTextures(1, &hdrBrightTex_);
    glBindTexture(GL_TEXTURE_2D, hdrBrightTex_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, hdrBrightTex_, 0);

    // Tell GL we're drawing to both attachments
    GLenum attachments[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
    glDrawBuffers(2, attachments);

    // Depth renderbuffer
    glGenRenderbuffers(1, &hdrDepthRBO_);
    glBindRenderbuffer(GL_RENDERBUFFER, hdrDepthRBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, hdrDepthRBO_);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::fprintf(stderr, "PostProcessor: HDR FBO incomplete!\n");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcessor::initBlurFBOs(int w, int h)
{
    glGenFramebuffers(2, blurFBO_);
    glGenTextures(2, blurTex_);

    for (int i = 0; i < 2; ++i)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, blurFBO_[i]);
        glBindTexture(GL_TEXTURE_2D, blurTex_[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, blurTex_[i], 0);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            std::fprintf(stderr, "PostProcessor: blur FBO %d incomplete!\n", i);
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcessor::initQuad()
{
    glGenVertexArrays(1, &quadVAO_);
    glGenBuffers(1, &quadVBO_);
    glBindVertexArray(quadVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuadVerts), kQuadVerts, GL_STATIC_DRAW);
    // position (vec2)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    // texCoord (vec2)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);
}

void PostProcessor::cleanup()
{
    glDeleteFramebuffers(1, &hdrFBO_);
    glDeleteTextures(1, &hdrColorTex_);
    glDeleteTextures(1, &hdrBrightTex_);
    glDeleteRenderbuffers(1, &hdrDepthRBO_);

    glDeleteFramebuffers(2, blurFBO_);
    glDeleteTextures(2, blurTex_);

    glDeleteVertexArrays(1, &quadVAO_);
    glDeleteBuffers(1, &quadVBO_);
}

// ── Public API ────────────────────────────────────────────────────────────
void PostProcessor::bind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO_);
    glViewport(0, 0, width_, height_);

    // Clear depth and stencil buffers
    glClear(GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    // Clear main scene colour attachment (0) to our dark blue/grey background
    const GLfloat bgColor[] = {0.08f, 0.08f, 0.12f, 1.0f};
    glClearBufferfv(GL_COLOR, 0, bgColor);

    // Clear bright-pass colour attachment (1) to pure black! 
    // This ensures empty background parts do not contribute any base luminance to the bloom.
    const GLfloat black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glClearBufferfv(GL_COLOR, 1, black);
}

void PostProcessor::render()
{
    // ── Step 1: Gaussian blur (ping-pong) ─────────────────────────────
    // Start from the bright-extract texture; alternate horizontal/vertical.
    bool horizontal = true;
    bool firstPass = true;

    blurShader_.use();
    blurShader_.setInt("image", 0);

    int effectiveIterations = enabled_ ? blurIterations_ : 0;

    for (int i = 0; i < effectiveIterations * 2; ++i)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, blurFBO_[horizontal ? 1 : 0]);
        glViewport(0, 0, width_, height_);
        blurShader_.setBool("horizontal", horizontal);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,
                      firstPass ? hdrBrightTex_ : blurTex_[horizontal ? 0 : 1]);

        glDisable(GL_DEPTH_TEST);
        glBindVertexArray(quadVAO_);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        horizontal = !horizontal;
        firstPass = false;
    }

    // ── Step 2: Composite (HDR colour + blurred bloom → screen) ──────
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, width_, height_);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);

    compositeShader_.use();

    // Bind scene colour to unit 10
    glActiveTexture(GL_TEXTURE10);
    glBindTexture(GL_TEXTURE_2D, hdrColorTex_);
    compositeShader_.setInt("hdrScene", 10);

    // Bind blurred bloom to unit 11
    // If disabled or zero iterations use the unblurred bright texture
    GLuint bloomTex = (enabled_ && blurIterations_ > 0)
                          ? blurTex_[!horizontal]   // last written pong buffer
                          : hdrBrightTex_;
    glActiveTexture(GL_TEXTURE11);
    glBindTexture(GL_TEXTURE_2D, bloomTex);
    compositeShader_.setInt("bloomBlur", 11);

    compositeShader_.setFloat("bloomStrength", enabled_ ? bloomStrength_ : 0.0f);
    compositeShader_.setFloat("bloomThreshold", bloomThreshold_);

    glBindVertexArray(quadVAO_);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glEnable(GL_DEPTH_TEST); // restore for next frame
}

void PostProcessor::resize(int width, int height)
{
    width_ = width;
    height_ = height;
    cleanup();
    initHDRFBO(width, height);
    initBlurFBOs(width, height);
    initQuad();
}
