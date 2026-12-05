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
    m_physicsDebugSystem = std::make_unique<PhysicsDebugRenderSystem>();
    m_iconRenderSystem = std::make_unique<IconRenderSystem>(tm);
}

void DebugPass::Setup() {
}

void DebugPass::Execute(FrameContext &ctx) {
    m_physicsDebugSystem->Update(ctx, *m_shaderManager, "aabbDebug");

    m_iconRenderSystem->Update(ctx, *m_shaderManager, "icon");
}
