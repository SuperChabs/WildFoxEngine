#include "SkyboxPass.h"

SkyboxPass::SkyboxPass(ShaderManager *sm, GLuint vao, GLuint cubeMap)
    : RenderPass("SkyboxPass", sm), m_skyboxVAO(vao), m_cubeMapTexture(cubeMap) {
}

void SkyboxPass::Setup() {
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);

    m_shaderManager->Bind("skybox");
}

void SkyboxPass::Execute(FrameContext &ctx) {
    if (!m_enabled) return;

    Setup();

    BindTarget(ctx.sceneFBO, ctx.width, ctx.height);

    glBindVertexArray(m_skyboxVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_cubeMapTexture);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    Cleanup();
}

void SkyboxPass::Cleanup() {
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    m_shaderManager->Unbind();
}