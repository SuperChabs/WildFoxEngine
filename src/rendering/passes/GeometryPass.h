#pragma once

#include "rendering/passes/RenderPass.h"
#include "ECS/World.h"
#include "resource/shader/ShaderManager.h"

class GeometryPass : public RenderPass {
    static constexpr int SHADOW_MAP_TEXTURE_SLOT = 6;
    static constexpr int CUBE_SHADOW_MAP_TEXTURE_SLOT = 4;

public:
    GeometryPass(ShaderManager *sm);

    void Setup() override;

    void Execute(FrameContext &ctx) override;

    void Cleanup() override;

private:
    static void CleanupShadowBinding();
};