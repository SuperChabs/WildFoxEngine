#include "UIPass.h"

#include "rendering/core/RenderStates.h"

UIPass::UIPass(ShaderManager *sm) : RenderPass("UIPass", sm) {
    m_shader = m_shaderManager->GetShader("hud");
    glGenVertexArrays(1, &m_emptyVAO);
}
UIPass::~UIPass() {
    glDeleteVertexArrays(1, &m_emptyVAO);
}

void UIPass::Setup() {
    RenderStates::Get().SetDepthState(DepthType::DEPTH_NONE);
    RenderStates::Get().SetRasterState(RasterType::RASTER_NO_CULL);
    RenderStates::Get().SetBlendState(BlendType::BLEND_OPAQUE);
}

void UIPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    Setup();

    BindTarget(ctx.targetFBO, ctx.width, ctx.height);

    m_shaderManager->Bind(m_shader);

    for (const auto &element : *ctx.uiElementDatas) {
        m_shader->SetVec2("uSize", {element.size.x, element.size.y});
        m_shader->SetVec2("uPos",{element.position.x, element.position.y});

        m_shader->SetVec4("uColor", element.rect.color);

        glBindVertexArray(m_emptyVAO);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
}