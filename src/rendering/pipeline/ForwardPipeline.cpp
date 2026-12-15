#include "ForwardPipeline.h"

#include "core/logging/Logger.h"
#include "rendering/passes/DebugPass.h"
#include "rendering/passes/GeometryPass.h"
#include "rendering/passes/PostPass.h"
#include "rendering/passes/ShadowPass.h"
#include "rendering/passes/SkyboxPass.h"
#include "rendering/passes/TransparentPass.h"
#include "rendering/passes/UIPass.h"

ForwardPipeline::ForwardPipeline(ShaderManager *sm, TextureManager *tm, ECSWorld *world,
        const GLuint skyVAO, const GLuint cubeMap)
    : RenderPipeline("ForwardPipeline", sm, tm, world), m_skyboxVAO(skyVAO), m_cubeMapTexture(cubeMap) {
}

void ForwardPipeline::Initialize() {
    Logger::Log(LogLevel::INFO, "Initializing Forward Rendering Pipeline");

    // --- ShadowPass ---
    auto shadowPass = std::make_unique<ShadowPass>(m_shaderManager);
    AddPass(std::move(shadowPass));
    Logger::Log(LogLevel::DEBUG, "ShadowPass created");

    // --- GeometryPass ---
    auto geometryPass = std::make_unique<GeometryPass>(m_shaderManager);
    AddPass(std::move(geometryPass));
    Logger::Log(LogLevel::DEBUG, "GeometryPass created");

    // --- SkyboxPass ---
    auto skyboxPass = std::make_unique<SkyboxPass>(m_shaderManager, m_skyboxVAO, m_cubeMapTexture);
    AddPass(std::move(skyboxPass));
    Logger::Log(LogLevel::DEBUG, "SkyboxPass created");

    // --- TransparentPass ---
    auto transparentPass = std::make_unique<TransparentPass>(m_shaderManager);
    AddPass(std::move(transparentPass));
    Logger::Log(LogLevel::DEBUG, "TransparentPass created");

    // --- UIPass ---
    auto uiPass = std::make_unique<UIPass>(m_shaderManager);
    AddPass(std::move(uiPass));
    Logger::Log(LogLevel::DEBUG, "UIPass created");

    // --- PostPass ---
    auto postPass = std::make_unique<PostPass>(m_shaderManager);
    AddPass(std::move(postPass));
    Logger::Log(LogLevel::DEBUG, "PostPass created");

    // --- DebugPass ---
    auto debugPass = std::make_unique<DebugPass>(m_textureManager, m_shaderManager);
    AddPass(std::move(debugPass));
    Logger::Log(LogLevel::DEBUG, "DebugPass created");

    Logger::Log(LogLevel::INFO, "Forward pipeline initialized with " + std::to_string(GetPassCount()) + " passes");
}