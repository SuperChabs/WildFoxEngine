#include "RenderPipeline.h"

#include <glm/glm.hpp>
#include <utility>

#include "ECS/components/Camera.h"
#include "core/logging/Logger.h"
#include "rendering/GpuData.h"
#include "rendering/passes/PassContext.h"

RenderPipeline::RenderPipeline(std::string n, ShaderManager *sm, ECSWorld *world) :
        m_world(world), m_shaderManager(sm), m_name(std::move(n)) {
    Logger::Log(LogLevel::DEBUG, "RenderPipeline '" + m_name + "' constructed");

    // init LightUBO, reserve memory and bind
    m_gpuLightUBO = std::make_unique<UniformBufferObject>();
    m_gpuLightUBO->CreateUBO(sizeof(GpuDataLight));
    m_gpuLightUBO->BindBufferBaseToBindingPoint(GPU_LIGHT_UBO_SLOT);

    // init CameraUBO, reserve memory and bind
    m_gpuCameraUBO = std::make_unique<UniformBufferObject>();
    m_gpuCameraUBO->CreateUBO(sizeof(GpuCamera));
    m_gpuCameraUBO->BindBufferBaseToBindingPoint(GPU_CAMERA_UBO_SLOT);

    if (sizeof(GpuDataLight) != m_shaderManager->GetUniformBLockSize("basic", "LightBlock"))
        Logger::Log(LogLevel::ERROR, "size of GpuLight != size of GpuLight in shader");

}

void RenderPipeline::Execute(const GpuCamera &camera, int width, int height) {
    // -------------------------
    // Get data from all objects
    // -------------------------
    std::vector<ObjectData> objectDatas;

    m_world->Each<c_Mesh, c_Material, c_Visibility, c_Transform>(
    [&](const entt::entity e, const c_Mesh &mesh, const c_Material &mat, const c_Visibility &vis, const c_Transform &t) {
        if (!vis.isActive || !vis.visible) return;

        ObjectData data{};

        data.material   = mat;
        data.mesh       = mesh;
        data.visibility = vis;
        data.model      = m_world->GetGlobalTransform(e);

        objectDatas.push_back(data);
    });

    // -------------------------------
    // Get data from all light sources
    // -------------------------------
    std::vector<LightData> lightData;

    int8_t lightIdx     = 0;
    int8_t dirSpotCount = 0;
    int8_t pointCount   = 0;
    m_world->Each<c_Light, c_Transform>(
    [&](const entt::entity e, const c_Light &light, const c_Transform &transform) {
        if (!light.isActive || lightIdx >= MAX_LIGHTS) return;

        LightData data{};

        data.lightData = light;
        data.entity    = e;

        data.lightData.SyncWithTransform(transform);

        if (light.castShadows && light.type != LightType::NONE) {
            if (light.type == LightType::POINT && pointCount < MAX_POINT_LIGHTS) {
               data.shadowIndex = pointCount;

               Logger::Log(LogLevel::DEBUG, "Light type: ’Point’, shadowIdx: " + std::to_string(pointCount));

               pointCount++;
            }
            else if (light.type != LightType::POINT && dirSpotCount < MAX_DIR_SPOT_LIGHTS) {
               data.shadowIndex = dirSpotCount;

               Logger::Log(LogLevel::DEBUG, "Light type: ’Dir/Spot’, shadowIdx: " + std::to_string(dirSpotCount));

               dirSpotCount++;
            }
        }

        lightData.push_back(data);

        lightIdx++;
    });

    m_gpuCameraUBO->SetBufferData(0, &camera);

    GLint target = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &target);

    // -----------------------
    // Fill the frames context
    // -----------------------
    auto ctx = FrameContext{
        .objectDatas  = &objectDatas,
        .lightDatas   = &lightData,

        .view         = camera.view,
        .projection   = camera.projection,
        .cameraPos    = camera.cameraPos,

        .gpuLightUBO  = m_gpuLightUBO.get(),
        .gpuCameraUBO = m_gpuCameraUBO.get(),
        .targetFBO    = (GLuint)target,

        .width        = width,
        .height       = height
    };

    if (!m_sceneFBO) m_sceneFBO = std::make_unique<Framebuffer>(width, height);
    else if (m_sceneFBO->GetWidth() != width || m_sceneFBO->GetHeight() != height)
        m_sceneFBO->Resize(width, height);

    ctx.sceneFBO   = m_sceneFBO->GetID();
    ctx.sceneColor = m_sceneFBO->GetTextureID();

    // --------------------
    // Some OpenGL bullshit
    // --------------------
    glBindFramebuffer(GL_FRAMEBUFFER, ctx.sceneFBO);
    glViewport(0, 0, width, height);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // -----------------------
    // Execute each render pass
    // ------------------------
    for (const auto &pass: m_passes)
        if (pass && pass->IsEnabled())
            pass->Execute(ctx);
}

void RenderPipeline::AddPass(std::unique_ptr<RenderPass> pass) {
    if (!pass) {
        Logger::Log(LogLevel::ERROR, "Attempted to add null pass!");
        return;
    }

    const std::string passName = pass->GetName();
    m_passes.push_back(std::move(pass));
    Logger::Log(LogLevel::DEBUG, "Added pass: " + passName);
}

RenderPass *RenderPipeline::GetPass(const std::string &passName) const {
    for (auto &pass: m_passes)
        if (pass && pass->GetName() == passName)
            return pass.get();
    return nullptr;
}