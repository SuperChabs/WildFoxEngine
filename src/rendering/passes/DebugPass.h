/**
 * @file DebugPass.h
 * @brief 
 *
 * @author SuperChabs
 * @date 30.11.26
 */

#pragma once

#include <memory>

#include "RenderPass.h"
#include "rendering/systems/IconRenderSystem.h"
#include "rendering/systems/PhysicsDebugRenderSystem.h"

/**
 * @brief
 */
class DebugPass : public RenderPass {
    ShaderObj *m_shaderPhysicsDebug{};
    ShaderObj *m_shaderIcon{};

    std::unique_ptr<PhysicsDebugRenderSystem> m_physicsDebugSystem;
    std::unique_ptr<IconRenderSystem>         m_iconRenderSystem;

    TextureManager *m_textureManager;
    ShaderManager  *m_shaderManager;

public:
    DebugPass(TextureManager *tm, ShaderManager *sm);

    void Setup() override;
    void Execute(FrameContext &ctx) override;
};