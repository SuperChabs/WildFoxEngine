#pragma once

#include <imgui.h>

#include <string>
#include <memory>

#include "ECS/World.h"
#include "resource/material/MaterialManager.h"
#include "core/CommandManager.h"
#include "scene/serializer/SceneSerializer.h"
#include "rendering/core/Framebuffer.h"
#include "UI/EditorCamera.h"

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
#include "panels/controlPanels/PhysicsControlPanel.h"
#include "panels/controlPanels/RenderControlPanel.h"

#include "UI/windows/EditorViewportWindow.h"
#include "UI/windows/GameViewportWindow.h"

#include "Editor.h"

class DebugOverlay {
    entt::entity m_selected = entt::null;

    char m_scenePathBuf[512]  = "scene.json";
    char m_scriptPathBuf[256] = "assets/scripts/script.as";
    char m_entityNameBuf[128] = "New Entity";

    char m_modelPath[512]{};

    bool m_showOpenModelDialog   = false;
    bool m_showOpenPrefabsDialog = false;
    bool m_vsync                 = true;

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
    PhysicsControlPanel physicsControlPanel;

    EditorViewportWindow editorViewportWindow;
    GameViewportWindow   gameViewportWindow;

    std::unique_ptr<Framebuffer> editorFramebuffer;
    std::unique_ptr<Framebuffer> gameFramebuffer;

    std::vector<std::string> m_availableScenes;
    std::vector<std::string> m_availableObjects;
    int m_selectedScene = -1;
    int m_selectedObject = -1;
    bool m_scenesLoaded = false;

    std::string m_pendingDeleteScene;

    CodeEditor editor;

    constexpr static auto PrefabPrefix = "PrFb_";

public:
    bool visible = true;

    DebugOverlay();

    void Render(ECSWorld *ecs, MaterialManager *materialManager, SceneSerializer *ss, EditorCamera &editorCamera,
        PhysicsModule *physicsModule);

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
    void RenderSceneTab(SceneSerializer *ss);
    void RenderHierarchyTab(ECSWorld *ecs);
    void RenderEntityNode(entt::entity e, ECSWorld *ecs, entt::entity &toDelete,
        std::pair<entt::entity, entt::entity> &parentChild);
    void RenderInspectorTab(ECSWorld *ecs, MaterialManager *materialManager);
    void RenderUpperMenuTab();
    void RenderOpenModelDialog();
    void RenderPrefabsDialog();
    void RefreshAvailableScenes(SceneSerializer &ss);

    static std::vector<std::string> GetAvailableObjects();

    static void Execute(const char *name, const CommandArgs &args) {
        if (CommandManager::HasCommand(name))
            CommandManager::ExecuteCommand(name, args);
    }

    static void ExecuteItem(const char *label, const char *command) {
        if (ImGui::MenuItem(label))
            Execute(command);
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