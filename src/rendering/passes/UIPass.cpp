#include "UIPass.h"

#include "rendering/core/RenderStates.h"

UIPass::UIPass(ShaderManager *sm)
    : RenderPass("UIPass", sm) {
}

void UIPass::Setup() {
    RenderStates::Get().SetDepthState(DepthType::DEPTH_READ_ONLY);
    RenderStates::Get().SetRasterState(RasterType::RASTER_DEFAULT);
    RenderStates::Get().SetBlendState(BlendType::BLEND_ALPHA);
}

void UIPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    Setup();

    BindTarget(ctx.sceneFBO, ctx.width, ctx.height);
}