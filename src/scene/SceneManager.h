#pragma once

#include <glm/glm.hpp>

#include <string>

#include "core/EventBus.h"
#include "ECS/World.h"
#include "ECS/components/Components.h"

class SceneManager {
    ECSWorld *m_ecs;
    bool m_IsPlayMode = false;
    bool m_IsDebugPaused = false;

    std::string m_currentScenePath;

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
    std::string GetCurrentScenePath() { return m_currentScenePath; }

    void SetCurrentScenePath(const std::string &path) { m_currentScenePath = path; }
    void SetPlayMode(const bool playMode) { m_IsPlayMode = playMode; }

private:
    void RegisterSceneCommands();

    void RegisterDebugEvents();
};