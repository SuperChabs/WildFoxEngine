#pragma once

#include "rendering/passes/RenderPass.h"
#include "resource/shader/ShaderManager.h"

class UIPass : public RenderPass {
    ShaderObj *m_shader;

    GLuint m_emptyVAO = 0;

public:
    explicit UIPass(ShaderManager *sm);
    ~UIPass();

    void Setup() override;
    void Execute(FrameContext &ctx) override;
};