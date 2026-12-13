#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <glad/glad.h>

#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"
#include "ECS/components/Light.h"

class ShadowPass : public RenderPass {
    ShaderObj *m_shaderDepth{};
    ShaderObj *m_shaderCubeMapDepth{};

    std::vector<GLuint>    m_ShadowFBOs;
    std::vector<glm::mat4> m_LightSpaceMatrices;

    GLuint m_CubeShadowFBO      = 0;
    GLuint m_ShadowMapArray     = 0;
    GLuint m_CubeShadowMapArray = 0;

    float m_OrthoSize      = 30.0f;
    float m_NearPlane      = 1.0f;
    float m_FarPlane       = 100.0f;
    float m_shadowDistance = 80.0f;
    float m_casterMargin   = 50.0f;

    constexpr static int SHADOW_MAP_SIZE = 2048;

public:
    explicit ShadowPass(ShaderManager *sm);
    ~ShadowPass() override;

    void Setup() override;
    void Execute(FrameContext &ctx) override;
    void Clear();

    [[nodiscard]] static int GetShadowMapSize() { return SHADOW_MAP_SIZE; }

    void SetOrthoSize(const float size) { m_OrthoSize = size; }
    void SetFarPlane(const float farP)  { m_FarPlane = farP; }

private:
    void InitializeShadowMap(int count);
    void InitializeCubeShadowMap(int count);

    static std::array<glm::vec3, 8> GetFrustumCornersWS(const glm::mat4 &view, const glm::mat4 &projection,
        float sliceNear, float sliceFar);

    glm::mat4 BuildLightSpaceMatrix(const glm::vec3 &lightDir, const std::array<glm::vec3, 8> &corners) const;
    static glm::mat4 BuildSpotLightMatrix(const c_Light &light);
    static std::vector<glm::mat4> BuildPointSpaceMatrices(const c_Light &light);
};