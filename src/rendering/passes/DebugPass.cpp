/**
 * @file DebugPass.cpp
 * @brief 
 *
 * @author SuperChabs
 * @date 30.11.26
 */

#include "DebugPass.h"

DebugPass::DebugPass(TextureManager *tm, ShaderManager *sm)
        : RenderPass("DebugPass", sm), m_textureManager(tm), m_shaderManager(sm) {
    m_shaderPhysicsDebug = m_shaderManager->GetShader("aabbDebug");
    m_shaderIcon         = m_shaderManager->GetShader("icon");

    m_physicsDebugSystem = std::make_unique<PhysicsDebugRenderSystem>();
    m_iconRenderSystem = std::make_unique<IconRenderSystem>(tm);
}

void DebugPass::Setup() {
}

void DebugPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    BindTarget(ctx.targetFBO, ctx.width, ctx.height);

    m_iconRenderSystem->Update(ctx, *m_shaderManager, m_shaderIcon);
    m_physicsDebugSystem->Update(ctx, *m_shaderManager, m_shaderPhysicsDebug);
}
