#include "DebugOverlay.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <ranges>

#include "FileSelector.h"
#include "Toastr.h"
#include "builder/Builder.h"
#include "core/FilePath.h"
#include "core/logging/Logger.h"
#include "scene/SceneManager.h"
#include "scene/serializer/SceneSerializer.h"
#include "UI/style/EditorStyle.h"

namespace fs = std::filesystem;

namespace {
    constexpr ImVec2 DialogButton = {110.0f, 0.0f};

    bool IsValidSceneName(const std::string &name) {
        if (name.empty()) return false;

        return std::ranges::all_of(name, [](const char c) {
            return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-' || c == ' ';
        });
    }
}

// ---------------------------------------------------------------------------
// Scenes
// ---------------------------------------------------------------------------

void DebugOverlay::RefreshAvailableScenes() {
    m_availableScenes = m_ctx.serializer->GetAvailableScenes();
    std::ranges::sort(m_availableScenes);
    m_selectedScene = -1;
}

void DebugOverlay::RenderOpenSceneDialog() {
    if (m_showOpenSceneDialog) {
        RefreshAvailableScenes();
        ImGui::OpenPopup("Open Scene");
        m_showOpenSceneDialog = false;
    }

    ImGui::SetNextWindowSize({360, 0}, ImGuiCond_Appearing);
    if (!ImGui::BeginPopupModal("Open Scene", nullptr, ImGuiWindowFlags_NoSavedSettings))
        return;

    std::string toOpen;

    ImGui::BeginChild("##scenes", {0, 240}, ImGuiChildFlags_Borders);

    if (m_availableScenes.empty())
        ImGui::TextDisabled("No saved scenes yet");

    for (int i = 0; i < static_cast<int>(m_availableScenes.size()); i++) {
        const auto &name    = m_availableScenes[i];
        const bool  current = HasSceneFile() && name == GetSceneName();

        const std::string label = std::string(ICON_PX_CLAPPERBOARD "  ") + name + (current ? "  (open)" : "");

        if (ImGui::Selectable(label.c_str(), m_selectedScene == i, ImGuiSelectableFlags_AllowDoubleClick)) {
            m_selectedScene = i;

            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                toOpen = name;
        }

        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem(ICON_PX_TRASH "  Delete"))
                m_pendingDeleteScene = name;
            ImGui::EndPopup();
        }
    }

    ImGui::EndChild();

    ImGui::TextDisabled("Double-click to open, right-click to delete");
    ImGui::Spacing();

    const bool hasSelection = m_selectedScene >= 0 && m_selectedScene < static_cast<int>(m_availableScenes.size());

    ImGui::BeginDisabled(!hasSelection);
    if (EditorStyle::AccentButton("Open", DialogButton))
        toOpen = m_availableScenes[m_selectedScene];
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Cancel", DialogButton) || ImGui::Shortcut(ImGuiKey_Escape))
        ImGui::CloseCurrentPopup();

    if (!m_pendingDeleteScene.empty())
        ImGui::OpenPopup("Delete Scene?");

    if (ImGui::BeginPopupModal("Delete Scene?", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        ImGui::Text("Delete scene '%s'?", m_pendingDeleteScene.c_str());
        ImGui::TextColored(EditorStyle::Error, "This cannot be undone.");
        ImGui::Spacing();

        if (EditorStyle::AccentButton("Delete", DialogButton)) {
            m_ctx.serializer->DeleteScene(m_pendingDeleteScene);
            Logger::Log(LogLevel::INFO, "Deleted scene: " + m_pendingDeleteScene);

            if (HasSceneFile() && m_pendingDeleteScene == GetSceneName())
                m_ctx.sceneManager->SetCurrentScenePath("");

            m_pendingDeleteScene.clear();
            RefreshAvailableScenes();
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();
        if (ImGui::Button("Cancel", DialogButton)) {
            m_pendingDeleteScene.clear();
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    if (!toOpen.empty()) {
        OpenScene(toOpen);
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
}

void DebugOverlay::RenderSaveAsDialog() {
    if (m_showSaveAsDialog) {
        RefreshAvailableScenes();
        ImGui::OpenPopup("Save Scene As");
        m_showSaveAsDialog = false;
    }

    if (!ImGui::BeginPopupModal("Save Scene As", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
        return;

    if (ImGui::IsWindowAppearing())
        ImGui::SetKeyboardFocusHere();

    ImGui::SetNextItemWidth(300.0f);
    const bool enter = ImGui::InputTextWithHint("##sceneName", "Scene name", m_saveAsBuf, sizeof(m_saveAsBuf),
                                                ImGuiInputTextFlags_EnterReturnsTrue);

    const std::string name   = m_saveAsBuf;
    const bool        valid  = IsValidSceneName(name);
    const bool        exists = std::ranges::contains(m_availableScenes, name);

    if (!name.empty() && !valid)
        ImGui::TextColored(EditorStyle::Error, "Use letters, digits, spaces, '-' and '_'");
    else if (exists)
        ImGui::TextColored(EditorStyle::Warning, "A scene with this name exists and will be overwritten");
    else
        ImGui::TextDisabled("Saved to levels/%s", name.empty() ? "<name>" : name.c_str());

    ImGui::Spacing();

    ImGui::BeginDisabled(!valid);
    const bool save = EditorStyle::AccentButton("Save", DialogButton) || (enter && valid);
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Cancel", DialogButton) || ImGui::Shortcut(ImGuiKey_Escape)) {
        m_pendingAction = nullptr;
        ImGui::CloseCurrentPopup();
    }

    if (save && SaveSceneAs(name)) {
        ImGui::CloseCurrentPopup();

        if (m_pendingAction)
            std::exchange(m_pendingAction, nullptr)();
    }

    ImGui::EndPopup();
}

void DebugOverlay::RenderUnsavedChangesDialog() {
    if (m_showUnsavedDialog) {
        ImGui::OpenPopup("Unsaved Changes");
        m_showUnsavedDialog = false;
    }

    if (!ImGui::BeginPopupModal("Unsaved Changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
        return;

    ImGui::Text("Save changes to '%s'?", GetSceneName().c_str());
    ImGui::TextDisabled("Your changes will be lost if you don't save them.");
    ImGui::Spacing();

    if (EditorStyle::AccentButton("Save", DialogButton)) {
        ImGui::CloseCurrentPopup();

        if (!HasSceneFile())
            OpenSaveAsDialog();
        else if (SaveScene() && m_pendingAction)
            std::exchange(m_pendingAction, nullptr)();
    }

    ImGui::SameLine();
    if (ImGui::Button("Don't Save", DialogButton)) {
        ImGui::CloseCurrentPopup();

        m_sceneDirty = false;
        if (m_pendingAction)
            std::exchange(m_pendingAction, nullptr)();
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", DialogButton) || ImGui::Shortcut(ImGuiKey_Escape)) {
        m_pendingAction = nullptr;
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
}

// ---------------------------------------------------------------------------
// Models / prefabs
// ---------------------------------------------------------------------------

void DebugOverlay::RenderOpenModelDialog() {
    if (m_showOpenModelDialog) {
        m_availableObjects = GetAvailableObjects();
        m_selectedObject   = -1;
        ImGui::OpenPopup("Open Model");
        m_showOpenModelDialog = false;
    }

    if (!ImGui::BeginPopupModal("Open Model", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
        return;

    std::string toLoad;

    ImGui::BeginChild("##models", {320, 260}, ImGuiChildFlags_Borders);
    for (int i = 0; i < static_cast<int>(m_availableObjects.size()); i++) {
        const std::string label = fs::path(m_availableObjects[i]).filename().string();

        ImGui::PushID(i);
        if (ImGui::Selectable(label.c_str(), m_selectedObject == i, ImGuiSelectableFlags_AllowDoubleClick)) {
            m_selectedObject = i;

            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                toLoad = m_availableObjects[i];
        }
        ImGui::SetItemTooltip("%s", m_availableObjects[i].c_str());
        ImGui::PopID();
    }
    ImGui::EndChild();

    const bool hasSelection = m_selectedObject >= 0 && m_selectedObject < static_cast<int>(m_availableObjects.size());

    ImGui::BeginDisabled(!hasSelection);
    if (EditorStyle::AccentButton("Load", DialogButton))
        toLoad = m_availableObjects[m_selectedObject];
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Cancel", DialogButton) || ImGui::Shortcut(ImGuiKey_Escape))
        ImGui::CloseCurrentPopup();

    if (!toLoad.empty()) {
        Logger::Log(LogLevel::INFO, "Opening model: " + toLoad);
        CreateAndSelect([&toLoad] { Execute("onLoadModel", toLoad); });
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
}

void DebugOverlay::RenderPrefabsDialog() {
    if (m_showOpenPrefabsDialog) {
        ImGui::OpenPopup("Prefabs");
        m_showOpenPrefabsDialog = false;
    }

    if (!ImGui::BeginPopupModal("Prefabs", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
        return;

    constexpr auto formatPrefab = [](const std::string &prefabName) {
        std::string result;

        for (int i = 0; i < static_cast<int>(prefabName.size()); i++) {
            const char c = prefabName[i];

            if (i > 0 && std::isupper(static_cast<unsigned char>(c)) &&
                std::islower(static_cast<unsigned char>(prefabName[i - 1])))
                result += ' ';

            result += c;
        }

        return result;
    };

    const size_t prefixLength = std::strlen(PrefabPrefix);

    std::vector<std::string> prefabs;
    for (const auto &name : CommandManager::GetCommands() | std::views::keys)
        if (name.starts_with(PrefabPrefix))
            prefabs.emplace_back(name.substr(prefixLength));

    std::ranges::sort(prefabs);

    std::string toCreate;

    ImGui::BeginChild("##prefabs", {300, 220}, ImGuiChildFlags_Borders);

    if (prefabs.empty())
        ImGui::TextDisabled("No prefabs registered");

    for (const auto &prefabName : prefabs) {
        const std::string label = std::string(ICON_PX_PACKAGE "  ") + formatPrefab(prefabName);

        if (ImGui::Selectable(label.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick) &&
            ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
            toCreate = prefabName;
    }

    ImGui::EndChild();

    ImGui::TextDisabled("Double-click to create");
    ImGui::Spacing();

    if (ImGui::Button("Cancel", DialogButton) || ImGui::Shortcut(ImGuiKey_Escape))
        ImGui::CloseCurrentPopup();

    if (!toCreate.empty()) {
        const std::string commandName = std::string(PrefabPrefix) + toCreate;
        CreateAndSelect([&commandName] { CommandManager::ExecuteCommand(commandName, {}); });
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
}

std::vector<std::string> DebugOverlay::GetAvailableObjects() {
    const auto &folderPath = FilePath::RelativeToAbsolute("assets/objects/");
    std::vector<std::string> filePaths;

    try {
        for (const auto &entry : fs::recursive_directory_iterator(folderPath))
            if (entry.is_regular_file())
                filePaths.push_back(FilePath::AbsoluteToRelative(entry.path().string()));
    } catch (std::exception &e) {
        Logger::Log(LogLevel::ERROR, e.what());
    }

    std::ranges::sort(filePaths);

    return filePaths;
}

// ---------------------------------------------------------------------------
// Build
// ---------------------------------------------------------------------------

void DebugOverlay::RenderOpenBuildGameDialog() {
    if (m_showBuildGameDialog) {
        ImGui::OpenPopup("Build Game");
        m_showBuildGameDialog = false;
        m_lastBuildOk.reset();
    }

    if (!ImGui::BeginPopupModal("Build Game", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        return;

    auto &dialog = FileSelector::Instance();

    ImGui::TextUnformatted("Output folder");
    ImGui::SetNextItemWidth(400.0f);
    ImGui::InputTextWithHint("##buildPath", "/path/to/MyGame", m_buildPathBuf, sizeof(m_buildPathBuf));
    ImGui::SameLine();
    if (ImGui::Button(ICON_PX_FOLDER "  Browse...") && dialog.SelectDirectory())
        m_pickingBuildDir = true;

    if (m_pickingBuildDir && dialog.Render()) {
        if (dialog.SelectedDirectory()) {
            const auto picked = dialog.GetSelectedPath().generic_string();
            std::snprintf(m_buildPathBuf, sizeof(m_buildPathBuf), "%s", picked.c_str());
        }

        m_pickingBuildDir = false;
    }

    const fs::path outDir = m_buildPathBuf;
    std::error_code ec;

    const bool hasPath    = !outDir.empty();
    const bool isAbsolute = outDir.is_absolute();
    const bool notEmpty   = hasPath && fs::is_directory(outDir, ec) && !fs::is_empty(outDir, ec);
    const bool canBuild   = hasPath && isAbsolute;

    if (hasPath && !isAbsolute)
        ImGui::TextColored(EditorStyle::Error, "Path must be absolute");
    else if (notEmpty)
        ImGui::TextColored(EditorStyle::Warning, "Folder is not empty: existing files will be overwritten");

    if (hasPath && isAbsolute) {
        ImGui::TextDisabled("Executable: %s", (outDir / "bin").generic_string().c_str());
        ImGui::TextDisabled("Data:       %s", (outDir / "data").generic_string().c_str());
    }

    ImGui::Separator();

    if (m_lastBuildOk.has_value()) {
        if (*m_lastBuildOk)
            ImGui::TextColored(EditorStyle::Success, "Build succeeded: %s", m_lastBuildPath.c_str());
        else
            ImGui::TextColored(EditorStyle::Error, "Build failed, see log for details");
    }

    ImGui::BeginDisabled(!canBuild);
    if (EditorStyle::AccentButton(ICON_PX_TOOL_CASE "  Build", {120, 0})) {
        m_lastBuildOk   = Builder::Build(outDir);
        m_lastBuildPath = outDir.generic_string();

        if (*m_lastBuildOk) {
            Logger::Log(LogLevel::INFO, "Build: game built to " + m_lastBuildPath);
            Toastr::Instance().Success("Game built to " + m_lastBuildPath);
        } else {
            Toastr::Instance().Error("Game build failed");
        }
    }
    ImGui::EndDisabled();

    ImGui::SameLine();

    if (ImGui::Button("Close", {120, 0}))
        ImGui::CloseCurrentPopup();

    ImGui::EndPopup();
}
