/**
 * @file RenderDebugMode.cpp
 * @brief Wireframe + editor post-processing toggles
 *
 * @date 23.12.26
 */

#include "RenderDebugMode.h"

#include <imgui.h>

#include "UI/style/EditorStyle.h"
#include "core/CommandManager.h"

const char *RenderDebugMode::GetIcon() const {
    return ICON_PX_GRID_3X3;
}

void RenderDebugMode::RenderPanel(const EditorContext &) {
    ImGui::SeparatorText("Scene View");

    bool changed = ImGui::Checkbox("Wireframe", &m_wireframe);
    changed     |= ImGui::Checkbox("Post-Processing", &m_postProcess);

    if (changed)
        Apply(m_wireframe, m_postProcess);

    ImGui::TextDisabled("Affects only the Scene view");
}

void RenderDebugMode::OnEnable() {
    Apply(m_wireframe, m_postProcess);
}

void RenderDebugMode::OnDisable() {
    Apply(false, true);
}

void RenderDebugMode::Apply(const bool wireframe, const bool postProcess) const {
    CommandManager::ExecuteCommand("setWireframe",         {wireframe});
    CommandManager::ExecuteCommand("setEditorPostProcess", {postProcess});
}
