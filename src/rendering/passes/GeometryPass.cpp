#include "GeometryPass.h"

#include <string>

#include "ECS/components/Rendering.h"
#include "core/CommandManager.h"
#include "rendering/GpuData.h"
#include "rendering/core/RenderStates.h"

static constexpr int SHADOW_MAP_SLOT = 6;
static constexpr int CUBE_SHADOW_MAP_SLOTS = 4;

GeometryPass::GeometryPass(ShaderManager *sm)
    : RenderPass("GeometryPass", sm){
}

void GeometryPass::Setup() {
    RenderStates::Get().SetDepthState(DepthType::DEPTH_DEFAULT);

    if (m_enableWireframe)
        RenderStates::Get().SetRasterState(RasterType::RASTER_WIREFRAME);
    else
        RenderStates::Get().SetRasterState(RasterType::RASTER_DEFAULT);

    RenderStates::Get().SetBlendState(BlendType::BLEND_OPAQUE);
}

void GeometryPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    EnableWireframe(ctx.settings->enableWireframe);

    Setup();

    BindTarget(ctx.sceneFBO, ctx.width, ctx.height);

    const std::string shaderName = "basic";

    m_shaderManager->Bind(shaderName);

    bool shadowsEnabled = false;

    for (int i = 0; i < ctx.shadows.lightMatrices->size(); i++)
        m_shaderManager->SetMat4(
            shaderName, "lightSpaceMatrices[" + std::to_string(i) + "]", ctx.shadows.lightMatrices->at(i));

    if (ctx.shadows.dirSpotArray != 0) {
        shadowsEnabled = true;
        m_shaderManager->SetBool(shaderName, "shadowsEnabled", true);

        m_shaderManager->SetInt(shaderName, "shadowMapArray", SHADOW_MAP_SLOT);
        glActiveTexture(GL_TEXTURE0 + SHADOW_MAP_SLOT);
        glBindTexture(GL_TEXTURE_2D_ARRAY, ctx.shadows.dirSpotArray);

        m_shaderManager->SetInt(shaderName, "shadowCubeArray", CUBE_SHADOW_MAP_SLOTS);
        m_shaderManager->SetFloat(shaderName, "pointLightFarPlane", 100.0f);
        glActiveTexture(GL_TEXTURE0 + CUBE_SHADOW_MAP_SLOTS);
        glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, ctx.shadows.cubeArray);
    }

    if (!shadowsEnabled)
        m_shaderManager->SetBool(shaderName, "shadowsEnabled", false);

    // ----------------------------------
    // Translating CpuLight into GpuLight
    // ----------------------------------
    int lightIndex = 0;
    GpuDataLight gpuDataLight{};
    auto &gpuLights = gpuDataLight.lights;

    for (auto &lightData : *ctx.lightDatas) {
        auto &light     = lightData.lightData;

        const int8_t shadowIndex = lightData.shadowIndex;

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

    gpuDataLight.numLights = lightIndex;

    // pass lights data into shader programs
    ctx.gpuLightUBO->SetBufferData(0, &gpuDataLight);

    // ---------------
    // Render geometry
    // ---------------
    for (const auto &objectData : *ctx.objectDatas) {
        const auto &vis   = objectData.visibility;
        const auto &mat   = objectData.material;
        const auto &mesh  = objectData.mesh;
        const auto &model = objectData.model;

        if (!vis.isActive || !vis.visible) continue;

        m_shaderManager->SetMat4(shaderName, "model", model);

        if (mat.material) {
            if (mesh.mesh) {
                m_shaderManager->SetVec2(shaderName, "tiling", mat.tiling);
                mesh.mesh->Draw(*m_shaderManager, shaderName, mat.material);
            }
        } else {
            if (mesh.mesh)
                mesh.mesh->Draw(*m_shaderManager, shaderName);
        }
    }

    m_shaderManager->Unbind();

    glActiveTexture(GL_TEXTURE0 + SHADOW_MAP_TEXTURE_SLOT);
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
    glActiveTexture(GL_TEXTURE0 + CUBE_SHADOW_MAP_TEXTURE_SLOT);
    glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, 0);
}