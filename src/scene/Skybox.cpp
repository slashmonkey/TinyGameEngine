#include "scene/Skybox.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "stb_image.h"

// ── Unit-cube geometry ───────────────────────────────────────────────────────
// clang-format off
static constexpr float kSkyboxVerts[] = {
    -1, 1,-1,  -1,-1,-1,   1,-1,-1,   1,-1,-1,   1, 1,-1,  -1, 1,-1,
    -1,-1, 1,  -1,-1,-1,  -1, 1,-1,  -1, 1,-1,  -1, 1, 1,  -1,-1, 1,
     1,-1,-1,   1,-1, 1,   1, 1, 1,   1, 1, 1,   1, 1,-1,   1,-1,-1,
    -1,-1, 1,  -1, 1, 1,   1, 1, 1,   1, 1, 1,   1,-1, 1,  -1,-1, 1,
    -1, 1,-1,   1, 1,-1,   1, 1, 1,   1, 1, 1,  -1, 1, 1,  -1, 1,-1,
    -1,-1,-1,  -1,-1, 1,   1,-1,-1,   1,-1,-1,  -1,-1, 1,   1,-1, 1,
};
// clang-format on

// NDC quad (pos xy + uv)
static constexpr float kQuadVerts[] = {
    -1, 1, 0, 1,  -1,-1, 0, 0,   1,-1, 1, 0,
    -1, 1, 0, 1,   1,-1, 1, 0,   1, 1, 1, 1,
};

// Six capture orientations for rendering into a cubemap face
static const glm::mat4 kCaptureViews[6] = {
    glm::lookAt(glm::vec3(0), glm::vec3( 1, 0, 0), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3(-1, 0, 0), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 1, 0), glm::vec3(0, 0, 1)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0,-1, 0), glm::vec3(0, 0,-1)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 0, 1), glm::vec3(0,-1, 0)),
    glm::lookAt(glm::vec3(0), glm::vec3( 0, 0,-1), glm::vec3(0,-1, 0)),
};
static const glm::mat4 kCaptureProj =
    glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);

// ── Static helpers ───────────────────────────────────────────────────────────
void Skybox::createCubeVAO(GLuint& vao, GLuint& vbo)
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kSkyboxVerts), kSkyboxVerts, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

void Skybox::createQuadVAO(GLuint& vao, GLuint& vbo)
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuadVerts), kQuadVerts, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);
}

void Skybox::renderCube(GLuint vao)
{
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

// ── Cubemap loader ───────────────────────────────────────────────────────────
GLuint Skybox::loadCubemap(const std::vector<std::string>& faces)
{
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_CUBE_MAP, id);

    stbi_set_flip_vertically_on_load(false);

    int w, h, nc;
    for (unsigned int i = 0; i < 6; ++i)
    {
        unsigned char* data = stbi_load(faces[i].c_str(), &w, &h, &nc, 0);
        if (data)
        {
            GLenum fmt = (nc == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, fmt, w, h, 0, fmt,
                         GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
            std::cout << "Cubemap face: " << faces[i] << "\n";
        }
        else
        {
            std::cerr << "Cubemap face FAILED: " << faces[i] << "\n";
            stbi_image_free(data);
        }
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // Generate mips so the prefilter shader can sample lower-res faces
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

    return id;
}

// ── IBL baking ───────────────────────────────────────────────────────────────
void Skybox::bakeIBL()
{
    // Shared baking cube geometry
    GLuint bakeVAO, bakeVBO;
    createCubeVAO(bakeVAO, bakeVBO);

    GLuint captureFBO, captureRBO;
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);

    // ── 1. Irradiance map (32×32) ─────────────────────────────────────────
    const int IRR_SIZE = 32;
    glGenTextures(1, &irradianceMap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, irradianceMap_);
    for (int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F,
                     IRR_SIZE, IRR_SIZE, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    {
        Shader irrShader("shaders/ibl_irradiance.vert", "shaders/ibl_irradiance.frag");
        irrShader.use();
        irrShader.setInt("environmentMap", 0);
        irrShader.setMat4("projection", kCaptureProj);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapID_);

        glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
        glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, IRR_SIZE, IRR_SIZE);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);

        glViewport(0, 0, IRR_SIZE, IRR_SIZE);
        for (int i = 0; i < 6; ++i)
        {
            irrShader.setMat4("view", kCaptureViews[i]);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                   GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, irradianceMap_, 0);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            renderCube(bakeVAO);
        }
    }
    std::cout << "IBL: irradiance map baked.\n";

    // ── 2. Prefiltered specular map (128×128, 5 mip levels) ──────────────
    const int PF_SIZE = 128;
    const int MAX_MIPS = 5;
    glGenTextures(1, &prefilteredMap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, prefilteredMap_);
    for (int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F,
                     PF_SIZE, PF_SIZE, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

    {
        Shader pfShader("shaders/ibl_irradiance.vert", "shaders/ibl_prefilter.frag");
        pfShader.use();
        pfShader.setInt("environmentMap", 0);
        pfShader.setMat4("projection", kCaptureProj);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapID_);

        glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
        for (int mip = 0; mip < MAX_MIPS; ++mip)
        {
            int mipW = static_cast<int>(PF_SIZE * std::pow(0.5, mip));
            int mipH = mipW;
            float rough = static_cast<float>(mip) / static_cast<float>(MAX_MIPS - 1);

            glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mipW, mipH);
            glViewport(0, 0, mipW, mipH);

            pfShader.setFloat("roughness", rough);
            for (int i = 0; i < 6; ++i)
            {
                pfShader.setMat4("view", kCaptureViews[i]);
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                       GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, prefilteredMap_, mip);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                renderCube(bakeVAO);
            }
        }
    }
    std::cout << "IBL: prefiltered map baked.\n";

    // ── 3. BRDF LUT (512×512, RG16F) ─────────────────────────────────────
    const int LUT_SIZE = 512;
    glGenTextures(1, &brdfLUT_);
    glBindTexture(GL_TEXTURE_2D, brdfLUT_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16F, LUT_SIZE, LUT_SIZE, 0, GL_RG, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    {
        Shader lutShader("shaders/ibl_brdf_lut.vert", "shaders/ibl_brdf_lut.frag");

        GLuint quadVAO, quadVBO;
        createQuadVAO(quadVAO, quadVBO);

        glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
        glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, LUT_SIZE, LUT_SIZE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brdfLUT_, 0);

        glViewport(0, 0, LUT_SIZE, LUT_SIZE);
        lutShader.use();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        glDeleteVertexArrays(1, &quadVAO);
        glDeleteBuffers(1, &quadVBO);
    }
    std::cout << "IBL: BRDF LUT baked.\n";

    // ── Cleanup ───────────────────────────────────────────────────────────
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &captureFBO);
    glDeleteRenderbuffers(1, &captureRBO);
    glDeleteVertexArrays(1, &bakeVAO);
    glDeleteBuffers(1, &bakeVBO);
}

// ── Constructor / Destructor ─────────────────────────────────────────────────
Skybox::Skybox(const std::vector<std::string>& faces)
    : skyboxShader_("shaders/skybox.vert", "shaders/skybox.frag")
{
    cubemapID_ = loadCubemap(faces);
    initGeometry();

    skyboxShader_.use();
    skyboxShader_.setInt("skybox", 0);

    bakeIBL();
}

Skybox::~Skybox()
{
    glDeleteTextures(1, &cubemapID_);
    glDeleteTextures(1, &irradianceMap_);
    glDeleteTextures(1, &prefilteredMap_);
    glDeleteTextures(1, &brdfLUT_);
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
}

// ── Geometry ─────────────────────────────────────────────────────────────────
void Skybox::initGeometry()
{
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kSkyboxVerts), kSkyboxVerts, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

// ── Render ────────────────────────────────────────────────────────────────────
void Skybox::draw(const glm::mat4& view, const glm::mat4& projection) const
{
    glDepthFunc(GL_LEQUAL);

    skyboxShader_.use();
    skyboxShader_.setMat4("view", view);
    skyboxShader_.setMat4("projection", projection);

    glBindVertexArray(vao_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapID_);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    glDepthFunc(GL_LESS);
}
