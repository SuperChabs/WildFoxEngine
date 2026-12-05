#pragma once

#include <memory>
#include <chrono>

#include <glm/glm.hpp>
#include <glad/glad.h>

#include "rendering/pipeline/RenderPipeline.h"
#include "rendering/RenderingTypes.h"
#include "resource/shader/ShaderManager.h"
#include "resource/texture/TextureManager.h"
#include "ECS/World.h"

static constexpr int SHADOW_MAP_SLOT = 6;
static constexpr int CUBE_SHADOW_MAP_SLOTS = 4;

class Renderer {
    std::unique_ptr<RenderPipeline> m_forwardRenderPipeline;

    ShaderManager *m_shaderManager;
    ECSWorld *m_world;

    RenderDebugSettings m_debugSettings;

    bool m_initialized = false;

    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    TimePoint frameStart;
    TimePoint lastFPSUpdate;
    int frameCount = 0;
    int fpsFrameCount = 0;

public:
    Renderer(ShaderManager *sm, ECSWorld *w, TextureManager *tm);

    ~Renderer();

    bool Initialize(GLuint skyboxVAO, GLuint cubeMapTexture);
    void Shutdown();

    void BeginFrame();
    void Render(const GpuCamera &camera, int width, int height, bool editorView = false);
    void EndFrame();

    [[nodiscard]] bool IsInitialized() const { return m_initialized; }
};