#include "Renderer.h"

#include <string>

#include "core/CommandManager.h"
#include "core/RenderStates.h"
#include "core/logging/Logger.h"
#include "rendering/pipeline/ForwardPipeline.h"
#include "rendering/pipeline/PipelineBuilder.h"

namespace {
    auto gameSettings = RenderDebugSettings{
        .enableWireframe = false,
        .enablePostProcess = true,
        .enableDebugPhysicsRender = false
    };
}

Renderer::Renderer(ShaderManager *sm, ECSWorld *w, TextureManager *tm) : m_shaderManager(sm), m_world(w) {
    if (!m_shaderManager)
        Logger::Log(LogLevel::ERROR, "Renderer: shaderManager is null!");
    if (!m_world)
        Logger::Log(LogLevel::ERROR, "Renderer: world is null!");


    CommandManager::RegisterCommand("setWireframe", [this](const CommandArgs &args) {
        const bool *enabled = GetArg<bool>(args, 0, "setWireframe");
        if (!enabled) return;

        m_debugSettings.enableWireframe = *enabled;
    });

    CommandManager::RegisterCommand("setEditorPostProcess", [this](const CommandArgs &args) {
        const bool *enabled = GetArg<bool>(args, 0, "setEditorPostProcess");
        if (!enabled) return;

        m_debugSettings.enablePostProcess = *enabled;
    });

    CommandManager::RegisterCommand("setDebugPhysicsRender", [this](const CommandArgs &args) {
        const bool *enabled = GetArg<bool>(args, 0, "setDebugPhysicsRender");
        if (!enabled) return;

        m_debugSettings.enableDebugPhysicsRender = *enabled;
    });
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(const GLuint skyboxVAO, const GLuint cubeMapTexture) {
    if (m_initialized) return true;

    // sets default render settings
    RenderStates::Get().ForceAll();

    PipelineBuilder builder;
    m_forwardRenderPipeline = builder
            .SetShaderManager(m_shaderManager)
            .SetWorld(m_world)
            .SetSkybox(skyboxVAO, cubeMapTexture)
            .SetType(PipelineType::FORWARD)
            .Build();

    if (!m_forwardRenderPipeline) {
        Logger::Log(LogLevel::ERROR, "Failed to build render pipeline");
        return false;
    }

    lastFPSUpdate = Clock::now();
    m_initialized = true;
    Logger::Log(LogLevel::INFO, "Renderer initialized successfully");
    return true;
}

void Renderer::BeginFrame() {
    if (!m_initialized) return;

    frameStart = Clock::now();

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render(const GpuCamera &camera, const int width, const int height, const bool editorView) {
    if (!m_initialized || !m_forwardRenderPipeline) return;


    m_forwardRenderPipeline->Execute(camera, width, height, editorView ? &m_debugSettings : &gameSettings);
}

void Renderer::EndFrame() {
    if (!m_initialized) return;

    const auto now = Clock::now();

    frameCount++;
    fpsFrameCount++;

    auto fpsDuration = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFPSUpdate);
    if (fpsDuration.count() >= 1000) {
        fpsFrameCount = 0;
        lastFPSUpdate = now;
    }
}

void Renderer::Shutdown() {
    if (!m_initialized) return;
    m_forwardRenderPipeline.reset();
    m_initialized = false;
    Logger::Log(LogLevel::INFO, "Renderer shutdown");
}