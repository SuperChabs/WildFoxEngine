#pragma once

#include "rendering/GpuData.h"
#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"

class GeometryPass : public RenderPass {
    ShaderObj *m_shader{};

    bool m_enableWireframe = false;

public:
    explicit GeometryPass(ShaderManager *sm);

    void Setup() override;
    void Execute(FrameContext &ctx) override;

    void EnableWireframe(const bool enable) { m_enableWireframe = enable; }

private:
    void PrepareData(GpuDataLight &data);
    void Render();
};