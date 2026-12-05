#include "IconRenderSystem.h"

#include <glm/gtc/matrix_transform.hpp>
#include "ECS/components/Icon.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/Transform.h"
#include "core/logging/Logger.h"
#include "rendering/core/RenderStates.h"

void IconRenderSystem::SetupQuad() {
    constexpr float quadVertices[] = {
        // positions   // texCoords
        -0.5f, 0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, 1.0f, 0.0f,

        -0.5f, 0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 1.0f, 1.0f
    };

    m_quadVAO = std::make_unique<VertexArray>();
    m_quadVBO = std::make_unique<VertexBuffer>();

    m_quadVBO->SetData(quadVertices, sizeof(quadVertices));
    m_quadVAO->Bind();
    m_quadVBO->Bind();

    m_quadVAO->AddAttribute(0, 2, GL_FLOAT, false, 4 * sizeof(float), 0);
    m_quadVAO->AddAttribute(1, 2, GL_FLOAT, false, 4 * sizeof(float), 2 * sizeof(float));

    m_quadVAO->Unbind();
}

IconRenderSystem::IconRenderSystem(TextureManager *tm)
    : m_textureManager(tm) {
    SetupQuad();
}

void IconRenderSystem::Update(FrameContext &ctx, ShaderManager &shaderManager, const std::string &shaderName) const {
    if (!m_textureManager) return;

    shaderManager.Bind(shaderName);

    RenderStates::Get().SetBlendState(BlendType::BLEND_ALPHA);

    for (auto &data : *ctx.iconDatas) {
        auto &icon      = data.icon;
        auto &transform = data.transform;

        if (icon.textureID == 0 && !icon.iconTexturePath.empty()) {
            icon.textureID = m_textureManager->LoadTexture(icon.iconTexturePath);
            if (icon.textureID == 0) {
                Logger::Log(LogLevel::WARNING, "Failed to load icon texture: " + icon.iconTexturePath);
                return;
            }
        }

        auto model = glm::mat4(1.0f);
        model = glm::translate(model, transform.position);

        if (icon.billboardMode) {
            model[0][0] = ctx.view[0][0];
            model[0][1] = ctx.view[1][0];
            model[0][2] = ctx.view[2][0];

            model[1][0] = ctx.view[0][1];
            model[1][1] = ctx.view[1][1];
            model[1][2] = ctx.view[2][1];

            model[2][0] = ctx.view[0][2];
            model[2][1] = ctx.view[1][2];
            model[2][2] = ctx.view[2][2];
        } else {
            model *= glm::mat4_cast(transform.rotation);
        }

        model = glm::scale(model, glm::vec3(icon.scale));

        shaderManager.SetMat4(shaderName, "model", model);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, icon.textureID);
        shaderManager.SetInt(shaderName, "iconTexture", 0);

        m_quadVAO->Bind();
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_quadVAO->Unbind();
    }

    shaderManager.Unbind();
}
