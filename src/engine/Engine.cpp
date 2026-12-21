#include "Engine.h"

#include <filesystem>
#include <fstream>

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

#include "ECS/components/Metadata.h"
#include "EngineCommandHandler.h"
#include "core/CommandManager.h"
#include "core/FilePath.h"
#include "core/logging/Logger.h"
#include "core/platform/Input.h"
#include "prefabs/PrefabsCommands.h"

void Engine::FramebufferSizeCallback(GLFWwindow *window, const int width, const int height) {
    glViewport(0, 0, width, height);
    if (const auto *engine = static_cast<Engine *>(glfwGetWindowUserPointer(window)))
        engine->m_coreModule->GetWindow()->SetSize(width, height);
}

void Engine::MouseCallback(GLFWwindow *window, const double xPos, const double yPos) {
    const auto *engine = static_cast<Engine *>(glfwGetWindowUserPointer(window));
    if (!engine) return;

    engine->m_coreModule->GetInput()->UpdateMousePosition(xPos, yPos);
}

bool Engine::OnInitialize() {
    Logger::Log(LogLevel::INFO, "Initializing WFE...");
    Logger::Log(LogLevel::INFO, "==================================");

    mm = GetModuleManager();
    m_coreModule = GetCoreModule();

    const auto *window = m_coreModule->GetWindow();
    m_glfwWin = window->GetGLFWWindow();

    glfwSetWindowUserPointer(m_glfwWin, this);

    window->SetFramebufferSizeCallback(FramebufferSizeCallback);
    window->SetCursorPosCallback(MouseCallback);
    window->SetScrollCallback(Input::ScrollCallback);

    m_ecsModule       = InitModule<ECSModule>();
    if (!m_ecsModule)        return false;

    m_resourceModule  = InitModule<ResourceModule>();
    if (!m_resourceModule)   return false;

    m_renderingModule = InitModule<RenderingModule>(m_glfwWin, m_ecsModule->GetECS(), mm);
    if (!m_renderingModule)  return false;

    m_sceneModule     = InitModule<SceneModule>(m_ecsModule->GetECS());
    if (!m_sceneModule)      return false;

    m_physicsModule   = InitModule<PhysicsModule>(m_ecsModule->GetECS());
    if (!m_physicsModule)    return false;

    m_audioModule     = InitModule<AudioModule>(m_ecsModule->GetECS());
    if (!m_audioModule)      return false;

    m_scriptModule    = InitModule<ScriptModule>(mm);
    if (!m_scriptModule)     return false;

    if (!OnInitializeHeir()) return false;

    m_ech = std::make_unique<EditorCommandHandler>(mm);
    m_ech->RegisterAllCommands();
    RegistrateCoreCommands();
    PrefabsCommands::RegisterPrefabsCommands(m_ecsModule, m_resourceModule);

    gameCam = m_ecsModule->GetECS()->CreateCamera("Game Camera", true);
    m_ecsModule->GetECS()->AddComponent<c_Persistent>(gameCam);

    if (!OnStart()) return false;

    Logger::Log(LogLevel::INFO, "==================================");
    Logger::Log(LogLevel::INFO, "Engine initialized successfully");

    return true;
}

void Engine::OnSimulation(const float deltaTime) {
    m_physicsModule->Update(deltaTime);
    m_scriptModule->GetScriptSystem()->FixedUpdate(*m_ecsModule->GetECS(), deltaTime);
}

void Engine::OnUpdate(const float deltaTime) {
    ProcessInput();

    if (const auto scene = m_sceneModule->GetSceneManager()->ConsumeSceneRequest())
        LoadGameScene(*scene);

    mm->UpdateAll(deltaTime);
}

bool Engine::OnStart() {
    const auto fullPath = FilePath::RelativeToAbsolute(GAME_CONFIG_PATH);
    std::ifstream file(fullPath);
    if (!file.is_open()) {
        Logger::Log(LogLevel::ERROR, std::string("Failed to open game config: ") + fullPath.string());
        return false;
    }

    const auto config = nlohmann::json::parse(file, nullptr, false);
    if (config.is_discarded() || !config.contains("startScene")) {
        Logger::Log(LogLevel::ERROR, "Game config has no startScene");
        return false;
    }

    return LoadGameScene(config["startScene"].get<std::string>());
}

bool Engine::LoadGameScene(const std::string &name) {
    auto *sceneManager = m_sceneModule->GetSceneManager();
    auto *serializer   = m_sceneModule->GetSceneSerializer();

    sceneManager->StopPlayMode();

    CommandManager::ExecuteCommand("onModelManagerCacheCleaning", {});

    const std::string filename = name + ".json";
    if (!serializer->LoadScene(filename, m_resourceModule->GetMaterialManager(), m_resourceModule->GetModelManager())) {
        Logger::Log(LogLevel::ERROR, "Failed to load game scene: " + name);
        return false;
    }

    sceneManager->SetCurrentScenePath((std::filesystem::path(serializer->GetSavesDirectory()) / name).string());
    sceneManager->StartPlayMode();
    m_physicsModule->SetShouldUpdate(true);

    Logger::Log(LogLevel::INFO, "Game scene loaded: " + name);
    return true;
}

void Engine::OnRender() {
    const auto &window = m_coreModule->GetWindow();

    OnRenderScene(0, {window->GetWidth(), window->GetHeight()});
}

void Engine::OnRenderScene(const GLuint framebufferID, const glm::vec2 viewportSize) const {
    auto *ecs          = m_ecsModule->GetECS();
    auto *renderer     = m_renderingModule->GetRenderer();

    const auto &camera      = ecs->GetComponent<c_Camera>(gameCam);
    const auto &transform   = ecs->GetComponent<c_Transform>(gameCam);
    const auto &orientation = ecs->GetComponent<c_CameraOrientation>(gameCam);

    const GpuCamera gameCamera = {
        .view       = orientation.GetViewMatrix(transform.position),
        .projection = camera.GetProjectionMatrix(viewportSize.x / viewportSize.y),
        .cameraPos  = transform.position,
        .nearZ      = camera.nearPlane
    };

    glBindFramebuffer(GL_FRAMEBUFFER, framebufferID);
    glViewport(0, 0, static_cast<GLsizei>(viewportSize.x), static_cast<GLsizei>(viewportSize.y));

    renderer->BeginFrame();
    renderer->Render(gameCamera, static_cast<int>(viewportSize.x), static_cast<int>(viewportSize.y));
    renderer->EndFrame();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Engine::OnShutdown() {
    Logger::Log(LogLevel::INFO, "Shutting down engine...");
    Logger::Log(LogLevel::INFO, "==================================");

    mm->ShutdownAll();

    Logger::Log(LogLevel::INFO, "==================================");
    Logger::Log(LogLevel::INFO, "Engine shutdown complete!");
}

bool Engine::ShouldAllowCameraControl() const {
    if (m_sceneModule &&m_sceneModule->GetSceneManager())
        return !m_sceneModule->GetSceneManager()->IsInPlayMode();

    return true;
}

Engine::Engine(const int w, const int h, const char* title)
    : Application(w, h, title) {
}

void Engine::ProcessInput() {
    const auto *input = m_coreModule->GetInput();

    if (input->IsKeyJustPressed(Key::KEY_F5)) {
        m_resourceModule->GetShaderManager()->ReloadAll();
        Logger::Log(LogLevel::INFO, "Reloaded all shaders");
    }
}

void Engine::RegistrateCoreCommands() {
    CommandManager::RegisterCommand("onExit",
        [this](const CommandArgs &) {
            Logger::Log(LogLevel::INFO, "Exit requested from menu");
            Stop();
        });

    CommandManager::RegisterCommand("onSetVSync",
        [this](const CommandArgs &args) {
            const bool *enabled = GetArg<bool>(args, 0, "onSetVSync");
            if (!enabled) return;

            m_coreModule->GetWindow()->SetVSync(*enabled);
            Logger::Log(LogLevel::INFO, std::string("VSync: ") + (*enabled ? "ON" : "OFF"));
        });
}