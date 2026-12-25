#pragma once

#include <glm/glm.hpp>

#include <optional>
#include <utility>
#include <string>

#include "core/EventBus.h"
#include "ECS/World.h"

class SceneManager {
    ECSWorld *m_ecs;
    bool m_IsPlayMode = false;
    bool m_IsDebugPaused = false;

    std::string m_currentScenePath;
    std::optional<std::string> m_requestedScene;

    SubscriberID m_onPause{};
    SubscriberID m_onResume{};

public:
    explicit SceneManager(ECSWorld *ecs);
    ~SceneManager();

    void StartPlayMode();
    void StopPlayMode();

    void PauseScripts();
    void ResumeScripts();

    [[nodiscard]] bool IsInPlayMode() const { return m_IsPlayMode; }
    [[nodiscard]] bool IsDebugPaused() const { return m_IsDebugPaused; }
    std::string GetCurrentScenePath() { return m_currentScenePath; }

    void SetCurrentScenePath(const std::string &path) { m_currentScenePath = path; }
    void SetPlayMode(const bool playMode) { m_IsPlayMode = playMode; }

    void RequestSceneLoad(const std::string &name) { m_requestedScene = name; }
    std::optional<std::string> ConsumeSceneRequest() { return std::exchange(m_requestedScene, std::nullopt); }

private:
    void RegisterSceneCommands();

    void RegisterDebugEvents();
};