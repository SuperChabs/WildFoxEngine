#pragma once

#include <imgui.h>

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ECS/World.h"
#include "core/CommandManager.h"
#include "rendering/core/Framebuffer.h"

#include "EditorContext.h"
#include "EditorSettings.h"

#include "panels/componentPanels/IconPanel.h"
#include "panels/componentPanels/LightPanel.h"
#include "panels/componentPanels/MaterialPanel.h"
#include "panels/componentPanels/ScriptPanel.h"
#include "panels/componentPanels/AudioPanel.h"
#include "panels/componentPanels/CameraPanel.h"
#include "panels/componentPanels/ColliderPanel.h"
#include "panels/componentPanels/RigidBodyPanel.h"
#include "panels/componentPanels/TagPanel.h"
#include "panels/componentPanels/TransformPanel.h"
#include "panels/componentPanels/UIRectPanel.h"

#include "UI/debug/DebugModeBar.h"
#include "UI/windows/EditorViewportWindow.h"
#include "UI/windows/GameViewportWindow.h"

#include "Editor.h"

class DebugOverlay {
    EditorContext m_ctx;
    entt::entity  m_selected = entt::null;

    // --- hierarchy ---
    char         m_hierarchySearch[128]{};
    char         m_renameBuf[128]{};
    entt::entity m_renaming              = entt::null;
    entt::entity m_lastSelected          = entt::null;
    bool         m_focusRename           = false;
    bool         m_sortAlphabetically    = false;
    bool         m_selectedFromHierarchy = false;
    bool         m_revealSelected        = false;

    // --- inspector ---
    char m_componentSearch[64]{};

    // --- scene state ---
    EditorSettings        m_settings;
    std::string           m_windowTitle;
    std::function<void()> m_pendingAction;
    bool                  m_sceneDirty  = false;
    bool                  m_wasPlaying  = false;
    bool                  m_startupDone = false;
    bool                  m_forceClose  = false;

    // --- dialogs ---
    char m_modelPath[512]{};
    char m_saveAsBuf[128]{};
    char m_buildPathBuf[512]{};

    bool m_showOpenModelDialog   = false;
    bool m_showOpenPrefabsDialog = false;
    bool m_showBuildGameDialog   = false;
    bool m_showOpenSceneDialog   = false;
    bool m_showSaveAsDialog      = false;
    bool m_showUnsavedDialog     = false;

    bool                m_pickingBuildDir = false;
    std::optional<bool> m_lastBuildOk;
    std::string         m_lastBuildPath;

    std::vector<std::string> m_availableScenes;
    std::vector<std::string> m_availableObjects;
    int                      m_selectedScene  = -1;
    int                      m_selectedObject = -1;
    std::string              m_pendingDeleteScene;

    // --- windows ---
    bool m_showHierarchy = true;
    bool m_showInspector = true;
    bool m_resetLayout   = false;
    bool m_focusScene    = true;
    bool m_vsync         = true;

    AudioPanel          audioPanel;
    TagPanel            tagPanel;
    TransformPanel      transformPanel;
    MaterialPanel       materialPanel;
    LightPanel          lightPanel;
    CameraPanel         cameraPanel;
    ScriptPanel         scriptPanel;
    IconPanel           iconPanel;
    RigidBodyPanel      rigidPanel;
    ColliderPanel       colliderPanel;

    DebugModeBar         debugModeBar;
    EditorViewportWindow editorViewportWindow;
    GameViewportWindow   gameViewportWindow;

    std::unique_ptr<Framebuffer> editorFramebuffer;
    std::unique_ptr<Framebuffer> gameFramebuffer;

    CodeEditor editor;

    constexpr static auto PrefabPrefix = "PrFb_";

    static constexpr auto HierarchyWindow = ICON_PX_BULLETLIST "  Hierarchy###Hierarchy";
    static constexpr auto InspectorWindow = ICON_PX_SLIDERS "  Inspector###Inspector";

public:
    bool visible = true;

    DebugOverlay();
    ~DebugOverlay();

    void Render(const EditorContext &ctx);

    [[nodiscard]] ImVec2 GetGraphicsViewportSize() const { return editorViewportWindow.GetViewportSize(); }
    [[nodiscard]] ImVec2 GetGraphicsViewportPose() const { return editorViewportWindow.GetViewportPos(); }
    [[nodiscard]] bool IsGraphicsViewportHovered() const { return editorViewportWindow.IsHovered(); }
    [[nodiscard]] bool IsGraphicsViewportFocused() const { return editorViewportWindow.IsFocused(); }

    [[nodiscard]] ImVec2 GetGameViewportSize() const { return gameViewportWindow.GetViewportSize(); }
    [[nodiscard]] ImVec2 GetGameViewportPos()  const { return gameViewportWindow.GetViewportPos(); }
    [[nodiscard]] bool IsGameViewportHovered() const { return gameViewportWindow.IsHovered(); }
    [[nodiscard]] bool IsGameViewportFocused() const { return gameViewportWindow.IsFocused(); }

    [[nodiscard]] Framebuffer *GetEditorFramebuffer() const { return editorFramebuffer.get(); }
    [[nodiscard]] Framebuffer *GetGameFramebuffer()   const { return gameFramebuffer.get(); }

    [[nodiscard]] EditorViewportWindow *GetEditorViewportWindow() { return &editorViewportWindow; }
    [[nodiscard]] GameViewportWindow *GetGameViewportWindow()     { return &gameViewportWindow; }

private:
    // --- frame / layout (DebugOverlay.cpp) ---
    void RenderMainMenu();
    void RenderCreateMenuItems(entt::entity parent);
    void RenderPlayControls();
    void RenderStatusBar();
    void RenderDockSpace();
    void BuildDefaultLayout(ImGuiID dockspaceId);
    void HandleShortcuts();
    void UpdateWindowTitle();
    void UpdatePlayState();
    void UpdateSelectionState();
    void RunStartup();

    // --- scene ---
    [[nodiscard]] std::string GetSceneName() const;
    [[nodiscard]] bool HasSceneFile() const;
    void RequestAction(std::function<void()> action);
    void NewScene();
    void OpenScene(const std::string &name);
    bool SaveScene();
    bool SaveSceneAs(const std::string &name);
    void OpenSaveAsDialog();
    void MarkDirty();

    // --- play mode ---
    [[nodiscard]] bool IsPlaying() const;
    [[nodiscard]] bool IsPaused() const;
    void Play();
    void Stop();
    void TogglePause();

    // --- selection ---
    void Select(entt::entity e);
    void DeleteSelected();
    void FocusSelected();
    void BeginRename(entt::entity e);
    void CreateAndSelect(const std::function<void()> &create);

    // --- panels (DebugOverlayPanels.cpp) ---
    void RenderHierarchyTab();
    void RenderHierarchyContextMenu();
    void RenderEntityNode(entt::entity e, entt::entity &toDelete, std::pair<entt::entity, entt::entity> &parentChild);
    void RenderFilteredEntities(const std::string &filter);
    bool RenderEntityLabel(entt::entity e, ImGuiTreeNodeFlags flags);
    void RenderInspectorTab();
    void RenderAddComponentPopup();
    [[nodiscard]] bool IsAncestorOf(entt::entity ancestor, entt::entity e);

    // --- dialogs (DebugOverlayDialogs.cpp) ---
    void RenderOpenModelDialog();
    void RenderPrefabsDialog();
    void RenderOpenBuildGameDialog();
    void RenderOpenSceneDialog();
    void RenderSaveAsDialog();
    void RenderUnsavedChangesDialog();
    void RefreshAvailableScenes();

    static std::vector<std::string> GetAvailableObjects();

    static void OnWindowClose(GLFWwindow *window);

    static void Execute(const char *name, const CommandArgs &args) {
        if (CommandManager::HasCommand(name))
            CommandManager::ExecuteCommand(name, args);
    }

    static void Execute(const char *name) {
        const CommandArgs args;
        Execute(name, args);
    }

    static void Execute(const char *name, const std::string &arg) {
        CommandArgs args;
        args.emplace_back(arg);
        Execute(name, args);
    }
};
