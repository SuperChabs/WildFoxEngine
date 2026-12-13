#include "SkyboxPass.h"

#include "rendering/core/RenderStates.h"

SkyboxPass::SkyboxPass(ShaderManager *sm, const GLuint vao, const GLuint cubeMap)
    : RenderPass("SkyboxPass", sm), m_skyboxVAO(vao), m_cubeMapTexture(cubeMap) {
    m_shader = m_shaderManager->GetShader("skybox");
}

void SkyboxPass::Setup() {
    RenderStates::Get().SetDepthState(DepthType::DEPTH_SKYBOX);
    RenderStates::Get().SetRasterState(RasterType::RASTER_NO_CULL);
    RenderStates::Get().SetBlendState(BlendType::BLEND_OPAQUE);
}

void SkyboxPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    Setup();

    m_shaderManager->Bind(m_shader);

    BindTarget(ctx.sceneFBO, ctx.width, ctx.height);

    glBindVertexArray(m_skyboxVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_cubeMapTexture);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    m_shaderManager->Unbind();
}