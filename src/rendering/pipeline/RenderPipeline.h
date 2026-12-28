#pragma once

#include <string>
#include <memory>
#include <vector>

#include "ECS/World.h"
#include "ECS/components/UI.h"
#include "rendering/GpuData.h"
#include "rendering/PassContext.h"
#include "rendering/core/Framebuffer.h"
#include "rendering/core/ShaderStorageBufferObject.h"
#include "rendering/core/UniformBufferObject.h"
#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"
#include "resource/texture/TextureManager.h"

class RenderPipeline {
    std::vector<std::unique_ptr<RenderPass>> m_passes;

    std::unique_ptr<Framebuffer>               m_sceneFBO;
    std::unique_ptr<UniformBufferObject>       m_gpuLightUBO;
    std::unique_ptr<UniformBufferObject>       m_gpuCameraUBO;
    std::unique_ptr<ShaderStorageBufferObject> m_SSBO;

    std::vector<ObjectData>      m_objectDatas{};
    std::vector<LightData>       m_lightDatas{};
    std::vector<IconData>        m_iconDatas{};
    std::vector<ColliderData>    m_colliderDatas{};
    std::vector<GpuInstanceData> m_instanceDatas{};
    std::vector<uiElementData>   m_uiElementDatas{};

    std::vector<DrawGroup> m_drawGroups{};
    std::vector<DrawGroup> m_transparentGroups{};

    std::vector<std::pair<ObjectData, float>> m_transparentDatas{};

protected:
    std::string     m_name;
    ECSWorld       *m_world;
    ShaderManager  *m_shaderManager;
    TextureManager *m_textureManager;

public:
    RenderPipeline(std::string n, ShaderManager *sm, TextureManager *tm, ECSWorld *world);
    virtual ~RenderPipeline() = default;

    virtual void Initialize() = 0;

    void Execute(const GpuCamera &camera, int width, int height, RenderDebugSettings *settings);
    void AddPass(std::unique_ptr<RenderPass> pass);

    [[nodiscard]] RenderPass *GetPass(const std::string &passName) const;

    [[nodiscard]] const std::string &GetName() const { return m_name; }
    [[nodiscard]] size_t GetPassCount()        const { return m_passes.size(); }
};
