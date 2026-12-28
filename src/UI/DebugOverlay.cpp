#include "DebugOverlay.h"

#include <filesystem>

#include <imgui_internal.h>

#include "ECS/components/Metadata.h"
#include "ECS/components/Transform.h"
#include "Toastr.h"
#include "UI/EditorCamera.h"
#include "UI/EditorPicking.h"
#include "UI/style/EditorStyle.h"
#include "core/CoreModule.h"
#include "core/logging/Logger.h"
#include "physics/PhysicsModule.h"
#include "resource/material/MaterialManager.h"
#include "scene/SceneManager.h"
#include "scene/serializer/SceneSerializer.h"

namespace fs = std::filesystem;

namespace {
    DebugOverlay *s_instance = nullptr;

    constexpr ImGuiInputFlags  Global      = ImGuiInputFlags_RouteGlobal;
    constexpr ImGuiWindowFlags SideBarFlags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings;
}

DebugOverlay::DebugOverlay() {
    editorFramebuffer = std::make_unique<Framebuffer>(1, 1);
    gameFramebuffer   = std::make_unique<Framebuffer>(1, 1);

    m_settings = EditorSettings::Load();
    s_instance = this;
}

DebugOverlay::~DebugOverlay() {
    if (s_instance == this)
        s_instance = nullptr;
}

void DebugOverlay::Render(const EditorContext &ctx) {
    if (!visible || !ctx.ecs) return;

    m_ctx = ctx;

    RunStartup();
    UpdatePlayState();
    UpdateSelectionState();
    HandleShortcuts();

    RenderMainMenu();
    RenderStatusBar();
    debugModeBar.RenderBar();
    RenderDockSpace();

    if (m_showHierarchy) {
        if (ImGui::Begin(HierarchyWindow, &m_showHierarchy))
            RenderHierarchyTab();
        ImGui::End();
    }

    if (m_showInspector) {
        if (ImGui::Begin(InspectorWindow, &m_showInspector)) {
            ImGuiContext &g = *ImGui::GetCurrentContext();
            const bool editedBefore = g.AnyIdHasBeenEditedThisFrame;
            g.AnyIdHasBeenEditedThisFrame = false;

            RenderInspectorTab();

            if (g.AnyIdHasBeenEditedThisFrame)
                MarkDirty();
            g.AnyIdHasBeenEditedThisFrame |= editedBefore;
        }
        ImGui::End();
    }

    editorViewportWindow.Render(*m_ctx.ecs, m_selected, editorFramebuffer.get(), m_ctx.editorCamera);
    if (editorViewportWindow.WasManipulated())
        MarkDirty();

    gameViewportWindow.Render(gameFramebuffer.get());

    if (m_focusScene) {
        ImGui::SetWindowFocus(EditorViewportWindow::WindowName);
        m_focusScene = false;
    }

    debugModeBar.RenderPanels(m_ctx);

    RenderOpenModelDialog();
    RenderPrefabsDialog();
    RenderOpenBuildGameDialog();
    RenderOpenSceneDialog();
    RenderSaveAsDialog();
    RenderUnsavedChangesDialog();

    editor.Render();

    UpdateWindowTitle();
}

// ---------------------------------------------------------------------------
// Frame state
// ---------------------------------------------------------------------------

void DebugOverlay::RunStartup() {
    if (m_startupDone) return;
    m_startupDone = true;

    if (m_ctx.window)
        glfwSetWindowCloseCallback(m_ctx.window, OnWindowClose);

    RefreshAvailableScenes();

    if (!m_settings.lastScene.empty() && std::ranges::contains(m_availableScenes, m_settings.lastScene))
        OpenScene(m_settings.lastScene);
}

void DebugOverlay::UpdatePlayState() {
    const bool playing = IsPlaying();
    if (playing == m_wasPlaying) return;

    m_wasPlaying = playing;

    if (playing)
        gameViewportWindow.SetOpen(true);

    ImGui::SetWindowFocus(playing ? GameViewportWindow::WindowName : EditorViewportWindow::WindowName);
}

void DebugOverlay::UpdateSelectionState() {
    if (m_selected != entt::null && !m_ctx.ecs->IsValid(m_selected))
        m_selected = entt::null;

    if (m_selected != m_lastSelected) {
        m_revealSelected = !m_selectedFromHierarchy && m_selected != entt::null;
        m_lastSelected   = m_selected;

        if (m_renaming != m_selected)
            m_renaming = entt::null;
    }

    m_selectedFromHierarchy = false;
}

void DebugOverlay::UpdateWindowTitle() {
    if (!m_ctx.window) return;

    std::string title = "WildFox Engine - " + GetSceneName() + (m_sceneDirty ? "*" : "");
    if (IsPlaying())
        title += IsPaused() ? "  [Paused]" : "  [Playing]";

    if (title == m_windowTitle) return;

    glfwSetWindowTitle(m_ctx.window, title.c_str());
    m_windowTitle = std::move(title);
}

void DebugOverlay::OnWindowClose(GLFWwindow *window) {
    if (!s_instance || s_instance->m_forceClose || !s_instance->m_sceneDirty)
        return;

    glfwSetWindowShouldClose(window, GLFW_FALSE);

    s_instance->RequestAction([window] {
        s_instance->m_forceClose = true;
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    });
}

// ---------------------------------------------------------------------------
// Shortcuts
// ---------------------------------------------------------------------------

void DebugOverlay::HandleShortcuts() {
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_S, Global))
        SaveScene();
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_S, Global))
        OpenSaveAsDialog();
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_N, Global) && !IsPlaying())
        RequestAction([this] { NewScene(); });
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_O, Global) && !IsPlaying())
        RequestAction([this] { m_showOpenSceneDialog = true; });
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_B, Global))
        m_showBuildGameDialog = true;
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_P, Global))
        IsPlaying() ? Stop() : Play();

    if (ImGui::GetIO().WantTextInput)
        return;
    if (ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel))
        return;
    if (IsPlaying() && gameViewportWindow.IsFocused())
        return;

    if (ImGui::Shortcut(ImGuiKey_W, Global))
        editorViewportWindow.SetGizmoOperation(ImGuizmo::TRANSLATE);
    if (ImGui::Shortcut(ImGuiKey_E, Global))
        editorViewportWindow.SetGizmoOperation(ImGuizmo::ROTATE);
    if (ImGui::Shortcut(ImGuiKey_R, Global))
        editorViewportWindow.SetGizmoOperation(ImGuizmo::SCALE);

    if (ImGui::Shortcut(ImGuiKey_F, Global))
        FocusSelected();
    if (ImGui::Shortcut(ImGuiKey_Delete, Global))
        DeleteSelected();
    if (ImGui::Shortcut(ImGuiKey_F2, Global))
        BeginRename(m_selected);
    if (ImGui::Shortcut(ImGuiKey_Escape, Global))
        m_selected = entt::null;
}

// ---------------------------------------------------------------------------
// Main menu
// ---------------------------------------------------------------------------

void DebugOverlay::RenderMainMenu() {
    ImGui::PushStyleColor(ImGuiCol_MenuBarBg, IsPlaying() ? ImVec4(0.32f, 0.14f, 0.05f, 1.0f) : EditorStyle::Bg1);
    const bool open = ImGui::BeginMainMenuBar();
    ImGui::PopStyleColor();

    if (!open) return;

    const bool playing   = IsPlaying();
    const bool hasTarget = m_selected != entt::null;

    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem(ICON_PX_FILE "  New Scene", "Ctrl+N", false, !playing))
            RequestAction([this] { NewScene(); });
        if (ImGui::MenuItem(ICON_PX_FOLDER "  Open Scene...", "Ctrl+O", false, !playing))
            RequestAction([this] { m_showOpenSceneDialog = true; });

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_SAVE "  Save", "Ctrl+S", false, !playing))
            SaveScene();
        if (ImGui::MenuItem(ICON_PX_SAVE "  Save As...", "Ctrl+Shift+S", false, !playing))
            OpenSaveAsDialog();

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_TOOL_CASE "  Build Game...", "Ctrl+B"))
            m_showBuildGameDialog = true;

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_LOGOUT "  Exit"))
            RequestAction([this] {
                m_forceClose = true;
                glfwSetWindowShouldClose(m_ctx.window, GLFW_TRUE);
            });

        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {
        ImGui::MenuItem(ICON_PX_UNDO "  Undo", "Ctrl+Z", false, false);
        ImGui::MenuItem(ICON_PX_REDO "  Redo", "Ctrl+Y", false, false);

        ImGui::Separator();

        // TODO: enable once ECSWorld can clone an entity
        ImGui::MenuItem(ICON_PX_COPY "  Duplicate", "Ctrl+D", false, false);

        if (ImGui::MenuItem(ICON_PX_PENCIL "  Rename", "F2", false, hasTarget))
            BeginRename(m_selected);
        if (ImGui::MenuItem(ICON_PX_TRASH "  Delete", "Del", false, hasTarget))
            DeleteSelected();

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_TARGET "  Focus", "F", false, hasTarget))
            FocusSelected();
        if (ImGui::MenuItem(ICON_PX_CLOSE "  Deselect", "Esc", false, hasTarget))
            m_selected = entt::null;

        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("GameObject")) {
        RenderCreateMenuItems(entt::null);
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Window")) {
        ImGui::MenuItem(HierarchyWindow, nullptr, &m_showHierarchy);
        ImGui::MenuItem(InspectorWindow, nullptr, &m_showInspector);

        bool sceneOpen = editorViewportWindow.IsOpen();
        if (ImGui::MenuItem(EditorViewportWindow::WindowName, nullptr, &sceneOpen))
            editorViewportWindow.SetOpen(sceneOpen);

        bool gameOpen = gameViewportWindow.IsOpen();
        if (ImGui::MenuItem(GameViewportWindow::WindowName, nullptr, &gameOpen))
            gameViewportWindow.SetOpen(gameOpen);

        if (ImGui::MenuItem(ICON_PX_SCRIPT "  Script Editor", nullptr, editor.IsVisible()))
            editor.Show();

        ImGui::Separator();

        if (ImGui::BeginMenu(ICON_PX_DEBUG "  Debug Modes")) {
            for (const auto &mode : debugModeBar.GetModes()) {
                const std::string label = std::string(mode->GetIcon()) + "  " + mode->GetName();
                if (ImGui::MenuItem(label.c_str(), nullptr, mode->IsActive()))
                    mode->SetActive(!mode->IsActive());
            }
            ImGui::EndMenu();
        }

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_SPEED_FAST "  VSync", nullptr, &m_vsync))
            Execute("onSetVSync", CommandArgs{m_vsync});

        ImGui::Separator();

        if (ImGui::MenuItem(ICON_PX_LAYOUT "  Reset Layout"))
            m_resetLayout = true;

        ImGui::EndMenu();
    }

    RenderPlayControls();

    ImGui::EndMainMenuBar();
}

void DebugOverlay::RenderCreateMenuItems(const entt::entity parent) {
    auto *ecs = m_ctx.ecs;

    if (ImGui::MenuItem(ICON_PX_CIRCLE "  Empty"))
        CreateAndSelect([ecs, parent] {
            const auto e = ecs->CreateEntity("Empty");
            ecs->AddComponent<c_Transform>(e);

            if (parent != entt::null)
                ecs->SetParent(e, parent);
        });

    if (parent != entt::null) return;

    ImGui::Separator();

    struct CreateItem { const char *label; const char *command; };

    constexpr CreateItem meshes[] = {
        {"Cube", "onCreateCube"}, {"Sphere", "onCreateSphere"}, {"Plane", "onCreatePlane"},
        {"Cylinder", "onCreateCylinder"}, {"Cone", "onCreateCone"}, {"Torus", "onCreateTorus"},
    };
    constexpr CreateItem lights[] = {
        {"Directional", "onCreateDirectionalLight"}, {"Point", "onCreatePointLight"}, {"Spot", "onCreateSpotLight"},
    };

    if (ImGui::BeginMenu(ICON_PX_BOX "  3D Object")) {
        for (const auto &[label, command] : meshes)
            if (ImGui::MenuItem(label))
                CreateAndSelect([command] { Execute(command); });
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu(ICON_PX_LIGHTBULB "  Light")) {
        for (const auto &[label, command] : lights)
            if (ImGui::MenuItem(label))
                CreateAndSelect([command] { Execute(command); });
        ImGui::EndMenu();
    }

    if (ImGui::MenuItem(ICON_PX_CAMERA "  Camera"))
        CreateAndSelect([] { Execute("onCreateCamera"); });
    if (ImGui::MenuItem(ICON_PX_VOLUME_3 "  Audio Source"))
        CreateAndSelect([] { Execute("onCreateAudioSource"); });
    if (ImGui::MenuItem(ICON_PX_SQUARE_DASHED_CURSOR "  Hitbox"))
        CreateAndSelect([] { Execute("onCreateBoxHitbox"); });

    if (ImGui::BeginMenu(ICON_PX_LAYOUT_SHARP "  UI")) {
        if (ImGui::MenuItem("Rect"))
            CreateAndSelect([] { Execute("onCreateUIRect"); });
        ImGui::EndMenu();
    }

    ImGui::Separator();

    if (ImGui::MenuItem(ICON_PX_FOLDER "  Model from File..."))
        m_showOpenModelDialog = true;
    if (ImGui::MenuItem(ICON_PX_PACKAGE "  Prefab..."))
        m_showOpenPrefabsDialog = true;
}

// ---------------------------------------------------------------------------
// Toolbar / status bar / dockspace
// ---------------------------------------------------------------------------

void DebugOverlay::RenderPlayControls() {
    const bool   playing = IsPlaying();
    const float  height  = ImGui::GetFrameHeight();
    const ImVec2 button  = {height * 1.4f, height};

    const float groupWidth = button.x * 3.0f + ImGui::GetStyle().ItemSpacing.x * 2.0f;
    ImGui::SameLine((ImGui::GetWindowWidth() - groupWidth) * 0.5f);

    if (!playing) {
        if (EditorStyle::AccentButton(ICON_PX_PLAY, button))
            Play();
        ImGui::SetItemTooltip("Play (Ctrl+P)");
    } else {
        if (EditorStyle::ToggleButton(ICON_PX_PLAY, true, button))
            Stop();
        ImGui::SetItemTooltip("Stop (Ctrl+P)");
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(!playing);

    if (EditorStyle::ToggleButton(ICON_PX_PAUSE, playing && IsPaused(), button))
        TogglePause();
    ImGui::SetItemTooltip("Pause");

    ImGui::SameLine();

    if (EditorStyle::ToggleButton(ICON_PX_STOP, false, button))
        Stop();
    ImGui::SetItemTooltip("Stop");

    ImGui::EndDisabled();
}

void DebugOverlay::RenderStatusBar() {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {10.0f, 3.0f});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, EditorStyle::Bg1);

    if (ImGui::BeginViewportSideBar("##StatusBar", ImGui::GetMainViewport(), ImGuiDir_Down,
                                    ImGui::GetFrameHeight(), SideBarFlags)) {
        ImGui::Text(ICON_PX_CLAPPERBOARD "  %s%s", GetSceneName().c_str(), m_sceneDirty ? " *" : "");

        ImGui::SameLine(0.0f, 24.0f);
        ImGui::TextDisabled("%zu entities", m_ctx.ecs->GetEntityCount());

        ImGui::SameLine(0.0f, 24.0f);
        if (!IsPlaying())
            ImGui::TextDisabled("Edit mode");
        else if (IsPaused())
            ImGui::TextColored(EditorStyle::Warning, ICON_PX_PAUSE "  Paused");
        else
            ImGui::TextColored(EditorStyle::FoxHi, ICON_PX_PLAY "  Playing");

        char fps[32];
        std::snprintf(fps, sizeof(fps), "%.0f FPS", ImGui::GetIO().Framerate);

        ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::CalcTextSize(fps).x - 12.0f);
        ImGui::TextDisabled("%s", fps);
    }
    ImGui::End();

    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

void DebugOverlay::RenderDockSpace() {
    const ImGuiID id = ImGui::GetID("WildFoxDockSpace");

    if (m_resetLayout || !ImGui::DockBuilderGetNode(id)) {
        BuildDefaultLayout(id);
        m_resetLayout = false;
        m_focusScene  = true;
    }

    ImGui::DockSpaceOverViewport(id, ImGui::GetMainViewport());
}

void DebugOverlay::BuildDefaultLayout(const ImGuiID dockspaceId) {
    ImGui::DockBuilderRemoveNode(dockspaceId);
    ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockspaceId, ImGui::GetMainViewport()->WorkSize);

    ImGuiID center     = dockspaceId;
    ImGuiID right      = ImGui::DockBuilderSplitNode(center, ImGuiDir_Right, 0.24f, nullptr, &center);
    ImGuiID outliner   = ImGui::DockBuilderSplitNode(right,  ImGuiDir_Up,    0.38f, nullptr, &right);
    ImGuiID debug      = ImGui::DockBuilderSplitNode(right,  ImGuiDir_Down,  0.40f, nullptr, &right);
    ImGuiID properties = right;

    ImGui::DockBuilderDockWindow(HierarchyWindow, outliner);
    ImGui::DockBuilderDockWindow(InspectorWindow, properties);
    ImGui::DockBuilderDockWindow(EditorViewportWindow::WindowName, center);
    ImGui::DockBuilderDockWindow(GameViewportWindow::WindowName, center);
    ImGui::DockBuilderDockWindow("Script Editor", center);

    for (const auto &mode : debugModeBar.GetModes())
        ImGui::DockBuilderDockWindow(DebugModeBar::PanelWindowName(*mode).c_str(), debug);

    ImGui::DockBuilderFinish(dockspaceId);
}

// ---------------------------------------------------------------------------
// Scene
// ---------------------------------------------------------------------------

std::string DebugOverlay::GetSceneName() const {
    if (!HasSceneFile()) return "Untitled";

    return fs::path(m_ctx.sceneManager->GetCurrentScenePath()).filename().string();
}

bool DebugOverlay::HasSceneFile() const {
    return m_ctx.sceneManager && !m_ctx.sceneManager->GetCurrentScenePath().empty();
}

void DebugOverlay::RequestAction(std::function<void()> action) {
    if (!m_sceneDirty) {
        action();
        return;
    }

    m_pendingAction     = std::move(action);
    m_showUnsavedDialog = true;
}

void DebugOverlay::NewScene() {
    Stop();
    Execute("onNewScene");

    m_ctx.sceneManager->SetCurrentScenePath("");
    m_selected   = entt::null;
    m_sceneDirty = false;
}

void DebugOverlay::OpenScene(const std::string &name) {
    Stop();
    Execute("onLoadScene", name);

    m_selected   = entt::null;
    m_sceneDirty = false;

    m_settings.lastScene = name;
    m_settings.Save();
}

bool DebugOverlay::SaveScene() {
    if (IsPlaying()) {
        Toastr::Instance().Warning("Stop the game before saving");
        return false;
    }

    if (!HasSceneFile()) {
        OpenSaveAsDialog();
        return false;
    }

    return SaveSceneAs(GetSceneName());
}

bool DebugOverlay::SaveSceneAs(const std::string &name) {
    if (!m_ctx.serializer->SaveScene(name + ".json", m_ctx.materialManager)) {
        Toastr::Instance().Error("Failed to save scene '" + name + "'");
        return false;
    }

    m_ctx.sceneManager->SetCurrentScenePath((fs::path(m_ctx.serializer->GetSavesDirectory()) / name).string());
    m_sceneDirty = false;

    m_settings.lastScene = name;
    m_settings.Save();

    Logger::Log(LogLevel::INFO, "Scene saved: " + name);
    Toastr::Instance().Success("Saved '" + name + "'");

    return true;
}

void DebugOverlay::OpenSaveAsDialog() {
    if (IsPlaying()) {
        Toastr::Instance().Warning("Stop the game before saving");
        return;
    }

    const std::string current = HasSceneFile() ? GetSceneName() : "";
    std::snprintf(m_saveAsBuf, sizeof(m_saveAsBuf), "%s", current.c_str());
    m_showSaveAsDialog = true;
}

void DebugOverlay::MarkDirty() {
    if (!IsPlaying())
        m_sceneDirty = true;
}

// ---------------------------------------------------------------------------
// Play mode
// ---------------------------------------------------------------------------

bool DebugOverlay::IsPlaying() const {
    return m_ctx.sceneManager && m_ctx.sceneManager->IsInPlayMode();
}

bool DebugOverlay::IsPaused() const {
    return m_ctx.sceneManager && m_ctx.sceneManager->IsDebugPaused();
}

void DebugOverlay::Play() {
    if (IsPlaying()) return;

    Execute("onPlayGame");

    if (IsPaused())
        m_ctx.sceneManager->ResumeScripts();
    if (m_ctx.physicsModule)
        m_ctx.physicsModule->SetPaused(false);
}

void DebugOverlay::Stop() {
    if (!IsPlaying()) return;

    Execute("onStopGame");

    if (m_ctx.physicsModule)
        m_ctx.physicsModule->SetPaused(false);

    m_ctx.coreModule->GetWindow()->SetCursorMode(GLFW_CURSOR_NORMAL);
    m_ctx.coreModule->GetInput()->ResetFirstMouse();
}

void DebugOverlay::TogglePause() {
    if (!IsPlaying()) return;

    const bool pause = !IsPaused();
    pause ? m_ctx.sceneManager->PauseScripts() : m_ctx.sceneManager->ResumeScripts();

    if (m_ctx.physicsModule)
        m_ctx.physicsModule->SetPaused(pause);
}

// ---------------------------------------------------------------------------
// Selection
// ---------------------------------------------------------------------------

void DebugOverlay::Select(const entt::entity e) {
    m_selected              = e;
    m_selectedFromHierarchy = true;
}

void DebugOverlay::DeleteSelected() {
    if (m_selected == entt::null) return;

    m_ctx.ecs->DestroyEntity(m_selected);
    m_selected = entt::null;
    MarkDirty();
}

void DebugOverlay::FocusSelected() {
    if (m_ctx.editorCamera)
        EditorViewportWindow::Focus(*m_ctx.ecs, m_selected, *m_ctx.editorCamera);
}

void DebugOverlay::BeginRename(const entt::entity e) {
    if (e == entt::null || !m_ctx.ecs->HasComponent<c_Tag>(e)) return;

    std::snprintf(m_renameBuf, sizeof(m_renameBuf), "%s", m_ctx.ecs->GetComponent<c_Tag>(e).name.c_str());

    m_renaming      = e;
    m_focusRename   = true;
    m_showHierarchy = true;
}

void DebugOverlay::CreateAndSelect(const std::function<void()> &create) {
    auto *ecs = m_ctx.ecs;

    const auto newestId = [ecs] {
        uint64_t     maxId  = 0;
        entt::entity newest = entt::null;

        ecs->Each<c_ID>([&](const entt::entity e, const c_ID &id) {
            if (newest == entt::null || id.id > maxId) {
                maxId  = id.id;
                newest = e;
            }
        });

        return std::make_pair(maxId, newest);
    };

    const auto [before, _] = newestId();
    create();
    const auto [after, newest] = newestId();

    if (newest != entt::null && after > before)
        m_selected = EditorPicking::ResolveSelectable(*ecs, newest);

    MarkDirty();
}
