#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <vector>

class Light;
class Shader;

// Context passed from World to every Drawable at render time.
struct RenderContext
{
    glm::mat4 view;
    glm::mat4 projection;
    glm::vec3 viewPos;
    const std::vector<std::shared_ptr<Light>>& lights;

    // Shadow-map data (directional light)
    glm::mat4 lightSpaceMatrix{1.0f};
    int shadowMapUnit = 1; // texture unit the shadow depth map is bound to

    // Bloom: luminance threshold for the bright-pass extract in each shader
    float bloomThreshold = 1.0f;

    // PCSS: virtual light size for penumbra estimation (world-space units)
    float lightSize = 4.0f;
    bool usePCSS = true;

    // IBL (Image-Based Lighting) maps — 0 means IBL not available
    unsigned int iblIrradiance  = 0; // GL_TEXTURE_CUBE_MAP
    unsigned int iblPrefilter   = 0; // GL_TEXTURE_CUBE_MAP (mipmapped)
    unsigned int iblBrdfLUT     = 0; // GL_TEXTURE_2D
};

class Drawable
{
  public:
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f}; // Euler angles (radians)
    glm::vec3 scale{1.0f};

    virtual ~Drawable() = default;
    virtual void update(float dt) {}
    virtual void draw(const RenderContext& ctx) const = 0;

    // Draw only geometry into the currently-active depth shader.
    // The caller (World) sets up the shader uniforms; the Drawable
    // just needs to submit its vertices.
    virtual void drawDepth(const Shader& depthShader) const {}

    // Compute model matrix from position / rotation / scale.
    glm::mat4 modelMatrix() const;
};
