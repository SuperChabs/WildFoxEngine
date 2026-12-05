#pragma once

#include <string>
#include <memory>

#include <glm/glm.hpp>

#include "ECS/World.h"
#include "rendering/PassContext.h"
#include "rendering/core/VertexArray.h"
#include "rendering/core/VertexBuffer.h"
#include "resource/shader/ShaderManager.h"
#include "resource/texture/TextureManager.h"

class IconRenderSystem {
    std::unique_ptr<VertexArray>  m_quadVAO;
    std::unique_ptr<VertexBuffer> m_quadVBO;
    TextureManager               *m_textureManager;

public:
    explicit IconRenderSystem(TextureManager *tm);

    void Update(FrameContext &ctx, ShaderManager &shaderManager, const std::string &shaderName) const;

private:
    void SetupQuad();
};
