#pragma once

#include <string>
#include <memory>

#include <glad/glad.h>

#include "rendering/pipeline/RenderPipeline.h"
#include "rendering/pipeline/ForwardPipeline.h"
#include "resource/shader/ShaderManager.h"
#include "ECS/World.h"
#include "core/logging/Logger.h"

enum class PipelineType {
    FORWARD,
    DEFERRED,
    CUSTOM
};

class PipelineBuilder {
    ShaderManager  *m_shaderManager  = nullptr;
    TextureManager *m_textureManager = nullptr;
    ECSWorld       *m_world          = nullptr;

    GLuint m_skyboxVAO = 0;
    GLuint m_cubeMapTexture = 0;

    PipelineType m_type = PipelineType::FORWARD;

public:

    PipelineBuilder &SetShaderManager(ShaderManager *sm) {
        m_shaderManager = sm;
        return *this;
    }

    PipelineBuilder &SetTextureManager(TextureManager *tm) {
        m_textureManager = tm;
        return *this;
    }

    PipelineBuilder &SetWorld(ECSWorld *w) {
        m_world = w;
        return *this;
    }

    PipelineBuilder &SetSkybox(GLuint vao, GLuint cubemap) {
        m_skyboxVAO = vao;
        m_cubeMapTexture = cubemap;
        return *this;
    }

    PipelineBuilder &SetType(PipelineType t) {
        m_type = t;
        return *this;
    }

    std::unique_ptr<RenderPipeline> Build() {
        Logger::Log(LogLevel::DEBUG, "PipelineBuilder::Build() checking components:");
        Logger::Log(LogLevel::DEBUG, "  - shaderManager: " + std::string(m_shaderManager ? "OK" : "NULL"));
        Logger::Log(LogLevel::DEBUG, "  - world: " + std::string(m_world ? "OK" : "NULL"));
        Logger::Log(LogLevel::DEBUG, "  - skyboxVAO: " + std::to_string(m_skyboxVAO));
        Logger::Log(LogLevel::DEBUG, "  - cubemapTexture: " + std::to_string(m_cubeMapTexture));

        if (!m_shaderManager || !m_world) {
            Logger::Log(LogLevel::ERROR, "PipelineBuilder: Missing required components");
            return nullptr;
        }

        std::unique_ptr<RenderPipeline> pipeline;

        switch (m_type) {
            case PipelineType::FORWARD:
                pipeline = std::make_unique<ForwardPipeline>(m_shaderManager,m_textureManager, m_world, m_skyboxVAO,
                    m_cubeMapTexture);
                break;

            case PipelineType::DEFERRED:
                Logger::Log(LogLevel::WARNING, "Deferred pipeline not implemented yet");
                return nullptr;

            case PipelineType::CUSTOM:
                Logger::Log(LogLevel::WARNING, "Custom pipeline requires manual setup");
                return nullptr;
        }

        if (pipeline) {
            pipeline->Initialize();
            Logger::Log(LogLevel::INFO, "Pipeline built successfully: " + pipeline->GetName());
        }

        return pipeline;
    }
};