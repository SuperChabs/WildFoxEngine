#pragma once

#include <glad/glad.h>

#include "ECS/World.h"
#include "rendering/pipeline/RenderPipeline.h"
#include "resource/shader/ShaderManager.h"
#include "resource/texture/TextureManager.h"

class ForwardPipeline : public RenderPipeline {
    GLuint m_skyboxVAO;
    GLuint m_cubeMapTexture;

public:
    ForwardPipeline(ShaderManager *sm, TextureManager *tm, ECSWorld *world, GLuint skyVAO, GLuint cubeMap);
    void Initialize() override;
};