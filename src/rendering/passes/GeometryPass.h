#pragma once

#include "rendering/GpuData.h"
#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"

class GeometryPass : public RenderPass {
    ShaderObj *m_shader{};
    GpuDataLight m_gpuDataLight{};

    bool m_enableWireframe = false;
    bool m_castShadows     = true;
    bool m_transparent     = false;

public:
    explicit GeometryPass(ShaderManager *sm);

    void Setup() override {}
    void Execute(FrameContext &ctx) override;

    void EnableWireframe(const bool enable)   { m_enableWireframe = enable; }
    void EnableCastShadows(const bool enable) { m_castShadows     = enable; }

protected:
    GeometryPass(const std::string &name, ShaderManager *sm, bool transparent);

private:
    void PassGeneralData(const FrameContext &ctx) const;
    void PassSpecificData(const FrameContext &ctx, ShaderObj *shader) const;
    void PrepareData(const FrameContext &ctx);
    void RenderGeometry(const FrameContext &ctx, const std::vector<DrawGroup> &groups) const;
};