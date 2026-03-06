#include "ShadowMap.h"

#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>

#include "Drawable.h"
#include "ResourceManager.h"

ShadowMap::ShadowMap()
{
    // ── Depth texture ──────────────────────────────────────────────
    glGenTextures(1, &depthTex);
    glBindTexture(GL_TEXTURE_2D, depthTex);
    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // Clamp to border so areas outside the light frustum appear unoccluded.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // ── Framebuffer ────────────────────────────────────────────────
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTex, 0);
    // No colour attachment – tell OpenGL there is none.
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        throw std::runtime_error("ShadowMap: framebuffer is not complete");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // ── Depth shader ───────────────────────────────────────────────
    shader = ResourceManager::getInstance().loadShader("depth", "shaders/depth.vert", "shaders/depth.frag");
}

ShadowMap::~ShadowMap()
{
    if (fbo)
        glDeleteFramebuffers(1, &fbo);
    if (depthTex)
        glDeleteTextures(1, &depthTex);
}

void ShadowMap::beginDepthPass(const glm::mat4& lsm)
{
    lightSpaceMat = lsm;

    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glClear(GL_DEPTH_BUFFER_BIT);

    // Activate the depth shader and upload the per-pass uniform once here.
    shader->use();
    shader->setMat4("lightSpaceMatrix", lightSpaceMat);

    // Cull front faces to eliminate shadow acne on solid objects.
    glCullFace(GL_FRONT);
}

void ShadowMap::endDepthPass()
{
    glCullFace(GL_BACK);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowMap::drawDepth(const Drawable& obj) const
{
    shader->use();
    shader->setMat4("lightSpaceMatrix", lightSpaceMat);
    shader->setMat4("model", obj.modelMatrix());
}

void ShadowMap::bindToUnit() const
{
    glActiveTexture(GL_TEXTURE0 + TEXTURE_UNIT);
    glBindTexture(GL_TEXTURE_2D, depthTex);
}
