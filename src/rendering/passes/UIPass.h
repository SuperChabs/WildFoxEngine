#pragma once

#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"

class UIPass : public RenderPass {
public:
    explicit UIPass(ShaderManager *sm);

    void Setup() override;
    void Execute(FrameContext &ctx) override;
};