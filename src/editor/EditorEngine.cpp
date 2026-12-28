/**
 * @file EditorEngine.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 20.12.26
 */

#include "EditorEngine.h"

#include <imgui.h>

bool EditorEngine::OnInitializeHeir() {
    m_uiModule = InitModule<UIModule>(m_ecsModule->GetECS(), mm, m_glfwWin);
    if (!m_uiModule) return false;

    m_sceneModule->GetSceneManager()->SetPlayMode(false);
    m_physicsModule->SetShouldUpdate(false);

    CommandManager::ExecuteCommand("onDebugPauseToggle", {});

    m_coreModule->GetWindow()->SetCursorMode(GLFW_CURSOR_NORMAL);
    m_coreModule->GetInput()->ResetFirstMouse();

    return true;
}

void EditorEngine::OnRender() {
    const auto &debugOverlay = m_uiModule->GetDebugOverlay();

    const auto &editorFB = debugOverlay->GetGameFramebuffer();
    const ImVec2 viewportSize = debugOverlay->GetGameViewportSize();

    if (debugOverlay->GetGameViewportWindow()->IsVisible())
        OnRenderScene(editorFB->GetID(), {viewportSize.x, viewportSize.y});
}

bool EditorEngine::LoadGameScene(const std::string &name) {
    Logger::Log(LogLevel::WARNING, "LoadScene(\"" + name + "\") works only in game build");
    return false;
}
