#pragma once

#include <memory>

#include <entt/entt.hpp>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "EngineCommandHandler.h"
#include "application/Application.h"
#include "core/ModuleManager.h"
#include "rendering/RenderingModule.h"
#include "resource/ResourceModule.h"
#include "ECS/ECSModule.h"
#include "scene/SceneModule.h"
#include "physics/PhysicsModule.h"
#include "scripting/ScriptModule.h"
#include "audio/AudioModule.h"

/// @file Engine.h
/// @brief Engine class
/// @author SuperChabs

/**
 * 
 */
class Engine : public Application {
    std::unique_ptr<EditorCommandHandler> m_ech;

    entt::entity gameCam = entt::null;

    constexpr static auto GAME_CONFIG_PATH = "assets/configs/game.json";

public:
    Engine(int w, int h, const char* title);

protected:
    ModuleManager   *mm{};

    CoreModule      *m_coreModule{};
    RenderingModule *m_renderingModule{};
    ResourceModule  *m_resourceModule{};
    ECSModule       *m_ecsModule{};
    ScriptModule    *m_scriptModule{};
    SceneModule     *m_sceneModule{};
    PhysicsModule   *m_physicsModule{};
    AudioModule     *m_audioModule{};

    GLFWwindow *m_glfwWin{};

    /**
     * @brief Initialize game engine
     * Initialize Modules and other stuff that wasn't initialized
     * in Application class
     * @return false if a required module failed to initialize
     */
    bool OnInitialize() override;

    virtual bool OnInitializeHeir() { return true; }
    virtual bool OnStart();

    virtual bool LoadGameScene(const std::string &name);

    void OnSimulation(float deltaTime) override;

    void OnUpdate(float deltaTime) override;

    void OnRender() override;
    void OnRenderScene(GLuint framebufferID, glm::vec2 viewportSize) const;

    void OnShutdown() override;

    bool ShouldAllowCameraControl() const override;

    /// @brief Registers and initializes a module
    /// @return the module, or nullptr if a required module failed to initialize
    template<typename T, typename... Args>
    T *InitModule(Args &&... args) {
        T *module = mm->RegisterModule<T>(std::forward<Args>(args)...);
        if (module->Initialize())
            return module;

        if (module->IsRequired()) {
            Logger::Log(LogLevel::CRITICAL, std::string(module->GetName()) + " failed to initialize");
            return nullptr;
        }

        Logger::Log(LogLevel::WARNING, std::string("Optional module failed to initialize: ") + module->GetName());
        return module;
    }

private:
    void ProcessInput();

    void RegistrateCoreCommands();

    static void FramebufferSizeCallback(GLFWwindow *window, int width, int height);
    static void MouseCallback(GLFWwindow *window, double xPos, double yPos);
};