#include "RenderPipeline.h"

#include <glm/glm.hpp>
#include <utility>

#include "core/logging/Logger.h"
#include "rendering/GpuData.h"
#include "rendering/core/RenderStates.h"

RenderPipeline::RenderPipeline(std::string n, ShaderManager *sm,TextureManager *tm,  ECSWorld *world) :
        m_world(world), m_shaderManager(sm), m_textureManager(tm), m_name(std::move(n)) {
    Logger::Log(LogLevel::DEBUG, "RenderPipeline '" + m_name + "' constructed");

    // init LightUBO, reserve memory and bind
    m_gpuLightUBO = std::make_unique<UniformBufferObject>();
    m_gpuLightUBO->CreateUBO(sizeof(GpuDataLight));
    m_gpuLightUBO->BindBufferBaseToBindingPoint(GPU_LIGHT_UBO_SLOT);

    if (sizeof(GpuDataLight) != m_shaderManager->GetUniformBLockSize("basic", "LightBlock"))
        Logger::Log(LogLevel::ERROR, "size of GpuLight != size of GpuLight in shader");

    // init CameraUBO, reserve memory and bind
    m_gpuCameraUBO = std::make_unique<UniformBufferObject>();
    m_gpuCameraUBO->CreateUBO(sizeof(GpuCamera));
    m_gpuCameraUBO->BindBufferBaseToBindingPoint(GPU_CAMERA_UBO_SLOT);

    if (sizeof(GpuCamera) != m_shaderManager->GetUniformBLockSize("basic", "CameraBlock"))
        Logger::Log(LogLevel::ERROR, "size of GpuCamera != size of GpuCamera in shader");

    m_SSBO = std::make_unique<ShaderStorageBufferObject>(GPU_INSTANCE_SSBO_SLOT);
    m_SSBO->CreateSSBO(sizeof(GpuInstanceData) * 32, GL_DYNAMIC_DRAW);
}

void RenderPipeline::Execute(const GpuCamera &camera, int width, int height, RenderDebugSettings *settings) {
    // clear datas
    m_objectDatas.clear();
    m_lightDatas.clear();
    m_iconDatas.clear();
    m_colliderDatas.clear();
    m_instanceDatas.clear();
    m_drawGroups.clear();

    // -------------------------
    // Get data from all objects
    // -------------------------
    m_world->Each<c_Mesh, c_Material, c_Visibility, c_Transform>(
    [&](const entt::entity e, const c_Mesh &mesh, const c_Material &mat, const c_Visibility &v, const c_Transform &) {
        if (!v.isActive || !v.visible) return;

        ObjectData data{};
        data.material   = mat;
        data.mesh       = mesh;
        data.model      = m_world->GetGlobalTransform(e);
        m_objectDatas.push_back(data);
    });

    // some magical stuff to lexicographical sort objects
    std::ranges::sort(m_objectDatas, [](const ObjectData &a, const ObjectData &b) {
        return std::tie(a.mesh.mesh, a.material.material, a.material.tiling.x, a.material.tiling.y) <
               std::tie(b.mesh.mesh, b.material.material, b.material.tiling.x, b.material.tiling.y);
    });

    for (size_t i = 0; i < m_objectDatas.size(); i++) {
        if (m_drawGroups.empty() || m_drawGroups.back() != m_objectDatas[i]) {
            DrawGroup group = {
                m_objectDatas[i].mesh,
                m_objectDatas[i].material,
                static_cast<uint32_t>(m_instanceDatas.size()),
                1
            };
            m_drawGroups.push_back(group);
        }
        else {
            m_drawGroups.back().count++;
        }

        using namespace glm;

        GpuInstanceData instanceData{};

        instanceData.modelMatrix  = m_objectDatas[i].model;
        instanceData.normalMatrix = mat3(transpose(inverse(instanceData.modelMatrix))); // some math

        m_instanceDatas.push_back(instanceData);
    }

    m_SSBO->SetData(m_instanceDatas.data(), m_instanceDatas.size() * sizeof(GpuInstanceData));

    // -------------------------------
    // Get data from all light sources
    // -------------------------------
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
               pointCount++;
            }
            else if (light.type != LightType::POINT && dirSpotCount < MAX_DIR_SPOT_LIGHTS) {
               data.shadowIndex = dirSpotCount;
               dirSpotCount++;
            }
        }

        m_lightDatas.push_back(data);

        lightIdx++;
    });
    m_gpuCameraUBO->SetBufferData(0, &camera);

    // -----------------------
    // Get data from all icons
    // -----------------------
    m_world->Each<c_Icon, c_Transform, c_Visibility>(
    [&](const entt::entity, const c_Icon &i, const c_Transform &t, const c_Visibility &v) {
        if (!v.isActive || !v.visible) return;

        IconData data{};

        data.transform = t;
        data.icon      = i;

        m_iconDatas.push_back(data);
    });

    // ---------------------------
    // Get data from all colliders
    // ---------------------------
    if (settings->enableDebugPhysicsRender)
        m_world->Each<c_Collider, c_Transform>(
        [&](const entt::entity, const c_Collider &c, const c_Transform &t) {

            ColliderData data{};

            data.transform = t;
            data.collider  = c;

            m_colliderDatas.push_back(data);
        });

    // -----------------------
    // Fill the frames context
    // -----------------------
    GLint target = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &target);

    auto ctx = FrameContext{
        .objectDatas   = &m_objectDatas,
        .lightDatas    = &m_lightDatas,
        .iconDatas     = &m_iconDatas,
        .colliderDatas = &m_colliderDatas,
        .drawGroups     = &m_drawGroups,

        .view         = camera.view,
        .projection   = camera.projection,
        .cameraPos    = camera.cameraPos,

        .gpuLightUBO  = m_gpuLightUBO.get(),
        .gpuCameraUBO = m_gpuCameraUBO.get(),

        .settings     = settings,

        .targetFBO    = (GLuint)target,

        .width        = width,
        .height       = height,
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

    RenderStates::Get().ForceAll(); // resets all render settings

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