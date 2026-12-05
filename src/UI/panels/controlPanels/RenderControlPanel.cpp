
/**
 * @file RenderControlPanel.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 05.12.26
 */

#include "RenderControlPanel.h"

#include <imgui.h>

#include "core/CommandManager.h"

void RenderControlPanel::Render() {
    static bool wireframe = false;
    if (ImGui::Checkbox("Wireframe", &wireframe))
        CommandManager::ExecuteCommand("setWireframe", {wireframe});

    static bool editorPostProcess = true;
    if (ImGui::Checkbox("Editor Post-Processing", &editorPostProcess))
        CommandManager::ExecuteCommand("setEditorPostProcess", {editorPostProcess});
}
