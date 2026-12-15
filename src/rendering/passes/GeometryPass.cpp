#include "GeometryPass.h"

#include <string>

#include "ECS/components/Rendering.h"
#include "core/CommandManager.h"
#include "rendering/GpuData.h"
#include "rendering/core/RenderStates.h"

static constexpr int SHADOW_MAP_TEXTURE_SLOT = 6;
static constexpr int CUBE_SHADOW_MAP_TEXTURE_SLOT = 4;

GeometryPass::GeometryPass(ShaderManager *sm) : GeometryPass("GeometryPass", sm, false) {}

GeometryPass::GeometryPass(const std::string &name, ShaderManager *sm, const bool transparent)
    : RenderPass(name, sm), m_transparent(transparent) {
    m_shader = m_shaderManager->GetShader("basic");
}

void GeometryPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    EnableWireframe(ctx.settings->enableWireframe);

    BindTarget(ctx.sceneFBO, ctx.width, ctx.height);

    PrepareData(ctx);
    PassGeneralData(ctx);
    RenderGeometry(ctx, m_transparent ? *ctx.transparentGroups : *ctx.drawGroups);

    m_shaderManager->Unbind();

    glActiveTexture(GL_TEXTURE0 + SHADOW_MAP_TEXTURE_SLOT);
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
    glActiveTexture(GL_TEXTURE0 + CUBE_SHADOW_MAP_TEXTURE_SLOT);
    glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, 0);
}

void GeometryPass::PassGeneralData(const FrameContext &ctx) const {
    if (ctx.shadows.dirSpotArray != 0) {
        glActiveTexture(GL_TEXTURE0 + SHADOW_MAP_TEXTURE_SLOT);
        glBindTexture(GL_TEXTURE_2D_ARRAY, ctx.shadows.dirSpotArray);
        glActiveTexture(GL_TEXTURE0 + CUBE_SHADOW_MAP_TEXTURE_SLOT);
        glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, ctx.shadows.cubeArray);
    }

    // pass lights data into shader programs
    ctx.gpuLightUBO->SetBufferData(0, &m_gpuDataLight);
}

void GeometryPass::PassSpecificData(const FrameContext &ctx, ShaderObj *shader) const {
    shader->SetMat4("lightSpaceMatrices", *ctx.shadows.lightMatrices);

    const bool shadowsEnabled = m_castShadows && ctx.shadows.dirSpotArray != 0;
    shader->SetBool("shadowsEnabled", shadowsEnabled);

    if (shadowsEnabled) {
        shader->SetInt("shadowMapArray", SHADOW_MAP_TEXTURE_SLOT);
        shader->SetInt("shadowCubeArray", CUBE_SHADOW_MAP_TEXTURE_SLOT);
        shader->SetFloat("pointLightFarPlane", 100.0f);
    }
}

void GeometryPass::PrepareData(const FrameContext &ctx) {
    int lightIndex = 0;
    auto &gpuLights = m_gpuDataLight.lights;

    // Translating CpuLight into GpuLight
    for (auto &lightData : *ctx.lightDatas) {
        auto &light     = lightData.lightData;

        const int16_t shadowIndex = lightData.shadowIndex;

        using namespace glm;
        gpuLights[lightIndex].ambient_linear        = vec4{light.ambient  * light.intensity, light.linear};
        gpuLights[lightIndex].diffuse_quadratic     = vec4{light.diffuse  * light.intensity, light.quadratic};
        gpuLights[lightIndex].specular_farPlane     = vec4{light.specular * light.intensity, max(light.radius, 100.0f)};
        gpuLights[lightIndex].direction_constant    = vec4{light.direction, light.constant};
        gpuLights[lightIndex].position              = light.position;
        gpuLights[lightIndex].shadowIndex_lightType = ivec2{shadowIndex, static_cast<int>(light.type)};
        gpuLights[lightIndex].inner_outer_cutoff    = vec2{cos(radians(light.innerCutoff)), cos(radians(light.outerCutoff))};

        lightIndex++;
    }

    m_gpuDataLight.numLights = lightIndex;
}

void GeometryPass::RenderGeometry(const FrameContext &ctx, const std::vector<DrawGroup> &groups) const {
    ShaderObj   *currentShader = nullptr;
    RenderParams currentParams{};
    bool         statesSet = false;

    for (const auto &group : groups) {
        const auto &mat    = group.material;
        const auto &mesh   = group.mesh;

        if (!mat.material || !mesh.mesh) continue;

        const auto base    = group.base;
        const auto count   = group.count;
        ShaderObj  *shader = mat.material->GetShaderObj() ? mat.material->GetShaderObj() : m_shader;
        RenderParams params = mat.material->GetParams();
        if (m_transparent) params.depthType = DepthType::DEPTH_READ_ONLY;

        if (shader != currentShader) {
            m_shaderManager->Bind(shader);
            PassSpecificData(ctx, shader);
            currentShader = shader;
        }

        if (!statesSet || params != currentParams) {
            RenderStates::Get().SetDepthState(params.depthType);

            if (m_enableWireframe)
                RenderStates::Get().SetRasterState(RasterType::RASTER_WIREFRAME);
            else
                RenderStates::Get().SetRasterState(params.rasterType);

            RenderStates::Get().SetBlendState(params.blendType);

            currentParams = params;
            statesSet     = true;
        }

        shader->SetVec2("tiling", mat.tiling);
        mesh.mesh->Draw(*m_shaderManager, shader, mat.material, base, count);
    }
}