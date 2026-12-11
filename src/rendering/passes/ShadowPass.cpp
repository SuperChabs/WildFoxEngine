#include "ShadowPass.h"

#include <cassert>

#include <glm/gtc/matrix_transform.hpp>

#include "ECS/components/Rendering.h"
#include "UI/UICameraController.h"
#include "core/logging/Logger.h"
#include "rendering/GpuData.h"
#include "rendering/core/RenderStates.h"

ShadowPass::ShadowPass(ShaderManager *sm) : RenderPass("ShadowPass", sm) {
    InitializeShadowMap(MAX_DIR_SPOT_LIGHTS);
    InitializeCubeShadowMap(MAX_POINT_LIGHTS);
}

ShadowPass::~ShadowPass() { Clear(); }

void ShadowPass::Setup() {
    RenderStates::Get().SetDepthState(DepthType::DEPTH_DEFAULT);
    RenderStates::Get().SetRasterState(RasterType::RASTER_NO_CULL);
    RenderStates::Get().SetBlendState(BlendType::BLEND_OPAQUE);
}

void ShadowPass::Execute(FrameContext &ctx) {
    assert(m_LightSpaceMatrices.size() == MAX_DIR_SPOT_LIGHTS && "LightSpaceMatrices not initialized!");
    assert(m_ShadowFBOs.size() == MAX_DIR_SPOT_LIGHTS && "ShadowFBOs not initialized!");

    if (!m_enabled)
        return;

    Setup();

    auto renderSceneDepth = [&] {
        const Mesh    *curMesh  = nullptr;
        GLuint   curBase  = 0;
        GLuint   curCount = 0;

        for (const auto &group : *ctx.drawGroups) {
            const Mesh *mesh = group.mesh.mesh.get();
            if (!mesh)
                continue;

            if (mesh == curMesh) {
                curCount += group.count;
                continue;
            }

            if (curMesh)
                curMesh->DrawDepthOnly(curBase, curCount);

            curMesh  = mesh;
            curBase  = group.base;
            curCount = group.count;
        }

        if (curMesh)
            curMesh->DrawDepthOnly(curBase, curCount);
    };

    m_shaderManager->Bind("shadow_depth");

    const auto frustumCorners = GetFrustumCornersWS(ctx.view, ctx.projection, 0.0f, m_shadowDistance);

    for (const auto &lightData: *ctx.lightDatas) {
        if (lightData.lightData.type == LightType::POINT)
            continue;

        const int16_t shadowIndex = lightData.shadowIndex;
        if (shadowIndex < 0)
            continue;

        auto &light = lightData.lightData;

        glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFBOs[shadowIndex]);
        glViewport(0, 0, m_ShadowMapSize, m_ShadowMapSize);
        glClear(GL_DEPTH_BUFFER_BIT);

        glm::mat4 lightMatrix;

        if (light.type == LightType::DIRECTIONAL)
            lightMatrix = BuildLightSpaceMatrix(glm::normalize(light.direction), frustumCorners);
        else if (light.type == LightType::SPOT)
            lightMatrix = BuildSpotLightMatrix(light);
        else
            continue;

        m_LightSpaceMatrices[shadowIndex] = lightMatrix;
        m_shaderManager->SetMat4("shadow_depth", "lightSpaceMatrix", lightMatrix);

        renderSceneDepth();
    }

    m_shaderManager->Unbind();

    m_shaderManager->Bind("shadowCubeMapDepth");
    glBindFramebuffer(GL_FRAMEBUFFER, m_CubeShadowFBO);
    glViewport(0, 0, m_ShadowMapSize, m_ShadowMapSize);
    glClear(GL_DEPTH_BUFFER_BIT);

    for (const auto &lightData: *ctx.lightDatas) {
        if (lightData.lightData.type != LightType::POINT)
            continue;

        auto &light = lightData.lightData;
        auto &shadowIndex = lightData.shadowIndex;

        if (shadowIndex < 0)
            continue;

        m_shaderManager->SetInt("shadowCubeMapDepth", "layerOffset", shadowIndex);

        auto matrices = BuildPointSpaceMatrices(light);
        for (int face = 0; face < 6; face++) {
            std::string name = "shadowMatrices[" + std::to_string(face) + "]";
            m_shaderManager->SetMat4("shadowCubeMapDepth", name, matrices[face]);
        }

        const float far = std::max(light.radius, 100.0f);
        m_shaderManager->SetVec3("shadowCubeMapDepth", "lightPos", light.position);
        m_shaderManager->SetFloat("shadowCubeMapDepth", "far_plane", far);

        renderSceneDepth();
    }

    auto &out = ctx.shadows;
    out.lightMatrices = &m_LightSpaceMatrices;
    out.cubeArray = m_CubeShadowMapArray;
    out.dirSpotArray = m_ShadowMapArray;

    glBindFramebuffer(GL_FRAMEBUFFER, ctx.targetFBO);
    glViewport(0, 0, ctx.width, ctx.height);
}

void ShadowPass::Clear() {
    if (!m_ShadowFBOs.empty()) {
        glDeleteFramebuffers(static_cast<GLsizei>(m_ShadowFBOs.size()), m_ShadowFBOs.data());
        m_ShadowFBOs.clear();
    }

    if (m_ShadowMapArray != 0) {
        glDeleteTextures(1, &m_ShadowMapArray);
        m_ShadowMapArray = 0;
    }

    if (m_CubeShadowFBO != 0) {
        glDeleteFramebuffers(1, &m_CubeShadowFBO);
        m_CubeShadowFBO = 0;
    }

    if (m_CubeShadowMapArray != 0) {
        glDeleteTextures(1, &m_CubeShadowMapArray);
        m_CubeShadowMapArray = 0;
    }
}

void ShadowPass::SetShadowMapSize(int size) {
    if (size == m_ShadowMapSize)
        return;
    m_ShadowMapSize = size;
    Clear();
    InitializeShadowMap(8);
}

void ShadowPass::InitializeShadowMap(int count) {
    m_ShadowFBOs.resize(count, 0);
    m_LightSpaceMatrices.resize(count, glm::mat4(1.0f));

    glGenFramebuffers(count, m_ShadowFBOs.data());

    glGenTextures(1, &m_ShadowMapArray);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_ShadowMapArray);
    glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_DEPTH_COMPONENT32F, m_ShadowMapSize, m_ShadowMapSize, count);

    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, borderColor);

    for (int i = 0; i < count; i++) {
        // framebuffers initializing
        glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFBOs[i]);
        glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_ShadowMapArray, 0, i);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE)
            Logger::Log(LogLevel::ERROR, "ShadowPass: FBO incomplete — status " + std::to_string(status));
        else
            Logger::Log(LogLevel::INFO,
                        "ShadowPass: shadow map FBO created (" + std::to_string(m_ShadowMapSize) + "px)");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowPass::InitializeCubeShadowMap(const int count) {
    glGenTextures(1, &m_CubeShadowMapArray);
    glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, m_CubeShadowMapArray);
    glTexStorage3D(GL_TEXTURE_CUBE_MAP_ARRAY, 1, GL_DEPTH_COMPONENT32F, m_ShadowMapSize, m_ShadowMapSize, count * 6);

    glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    // glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);

    glGenFramebuffers(1, &m_CubeShadowFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_CubeShadowFBO);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_CubeShadowMapArray, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
        Logger::Log(LogLevel::ERROR, "ShadowPass: Cube FBO incomplete — " + std::to_string(status));
    else
        Logger::Log(LogLevel::INFO, "ShadowPass: cube shadow map FBO created");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

std::array<glm::vec3, 8> ShadowPass::GetFrustumCornersWS(const glm::mat4 &view, const glm::mat4 &projection,
                                                         float sliceNear, float sliceFar) {
    const float near = projection[3][2] / (projection[2][2] - 1.0f);
    const float far = projection[3][2] / (projection[2][2] + 1.0f);

    const float tNear = glm::clamp((sliceNear - near) / (far - near), 0.0f, 1.0f);
    const float tFar = glm::clamp((sliceFar - near) / (far - near), 0.0f, 1.0f);

    const glm::mat4 invViewProj = glm::inverse(projection * view);

    std::array<glm::vec3, 8> corners{};
    int i = 0;
    for (const float x: {-1.0f, 1.0f})
        for (const float y: {-1.0f, 1.0f}) {
            glm::vec4 nearP = invViewProj * glm::vec4{x, y, -1.0f, 1.0f};
            glm::vec4 farP = invViewProj * glm::vec4{x, y, 1.0f, 1.0f};
            const glm::vec3 nearWS = glm::vec3(nearP) / nearP.w;
            const glm::vec3 farWS = glm::vec3(farP) / farP.w;

            corners[i++] = nearWS + (farWS - nearWS) * tNear;
            corners[i++] = nearWS + (farWS - nearWS) * tFar;
        }
    return corners;
}

glm::mat4 ShadowPass::BuildLightSpaceMatrix(const glm::vec3 &lightDir, const std::array<glm::vec3, 8> &corners) const {
    glm::vec3 center{0.0f};
    for (const auto &c: corners)
        center += c;
    center /= corners.size();

    float radius = 0.0f;
    for (const auto &c: corners)
        radius = std::max(radius, glm::length(c - center));
    radius = std::ceil(radius * 16.0f) / 16.0f; // quantize so float noise doesn't change the texel size

    const glm::vec3 dir = glm::normalize(lightDir);
    const glm::vec3 up = glm::abs(dir.y) > 0.99f ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    const glm::mat4 rotView = glm::lookAt(glm::vec3{0.0f}, dir, up);

    glm::vec3 centerLS = rotView * glm::vec4{center, 1.0f};
    const float texel = 2.0f * radius / m_ShadowMapSize;
    centerLS.x = std::floor(centerLS.x / texel) * texel;
    centerLS.y = std::floor(centerLS.y / texel) * texel;

    const float zBack = radius + m_casterMargin;
    const glm::mat4 lightView =
            glm::translate(glm::mat4{1.0f}, {-centerLS.x, -centerLS.y, -centerLS.z - zBack}) * rotView;

    const glm::mat4 lightProjection = glm::ortho(-radius, radius, -radius, radius, 0.0f, zBack + radius);

    return lightProjection * lightView;
}

glm::mat4 ShadowPass::BuildSpotLightMatrix(const c_Light &light) {
    const float fov = glm::radians(light.outerCutoff) * 2.0f;

    const glm::mat4 proj = glm::perspective(fov, 1.0f, 1.0f, std::max(light.radius, 100.0f));

    const glm::vec3 lightDir = glm::normalize(light.direction);
    auto up = glm::vec3(0, 1, 0);

    if (glm::abs(glm::dot(lightDir, up)) > 0.99f)
        up = glm::vec3(1, 0, 0);

    const glm::mat4 view = glm::lookAt(light.position, light.position + lightDir, up);

    return proj * view;
}

std::vector<glm::mat4> ShadowPass::BuildPointSpaceMatrices(const c_Light &light) {
    const float far = std::max(light.radius, 100.0f);
    const glm::mat4 proj = glm::perspective(glm::radians(90.0f), 1.0f, 1.0f, far);
    const glm::vec3 pos = light.position;

    return {proj * glm::lookAt(pos, pos + glm::vec3(1, 0, 0), glm::vec3(0, -1, 0)),
            proj * glm::lookAt(pos, pos + glm::vec3(-1, 0, 0), glm::vec3(0, -1, 0)),
            proj * glm::lookAt(pos, pos + glm::vec3(0, 1, 0), glm::vec3(0, 0, 1)),
            proj * glm::lookAt(pos, pos + glm::vec3(0, -1, 0), glm::vec3(0, 0, -1)),
            proj * glm::lookAt(pos, pos + glm::vec3(0, 0, 1), glm::vec3(0, -1, 0)),
            proj * glm::lookAt(pos, pos + glm::vec3(0, 0, -1), glm::vec3(0, -1, 0))};
}
