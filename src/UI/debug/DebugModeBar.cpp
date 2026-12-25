/**
 * @file DebugModeBar.cpp
 * @brief Vertical icon bar on the left of the editor that toggles debug modes
 *
 * @date 23.12.26
 */

#include "DebugModeBar.h"

#include <imgui.h>
#include <imgui_internal.h>

#include "PhysicsDebugMode.h"
#include "RenderDebugMode.h"
#include "UI/style/EditorStyle.h"

DebugModeBar::DebugModeBar() {
    Add<PhysicsDebugMode>();
    Add<RenderDebugMode>();
}

void DebugModeBar::RenderBar() {
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {6.0f, 8.0f});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, EditorStyle::Bg1);

    if (ImGui::BeginViewportSideBar("##DebugModeBar", ImGui::GetMainViewport(), ImGuiDir_Left, Width, flags)) {
        const float size = ImGui::GetContentRegionAvail().x;

        for (const auto &mode : m_modes) {
            ImGui::PushID(mode->GetName());

            if (EditorStyle::ToggleButton(mode->GetIcon(), mode->IsActive(), {size, size}))
                mode->SetActive(!mode->IsActive());

            ImGui::SetItemTooltip("%s debug", mode->GetName());
            ImGui::PopID();
        }
    }
    ImGui::End();

    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

void DebugModeBar::RenderPanels(const EditorContext &ctx) {
    for (const auto &mode : m_modes) {
        if (!mode->IsActive()) continue;

        bool open = true;
        const std::string title = PanelWindowName(*mode);

        ImGui::SetNextWindowSize({320, 400}, ImGuiCond_FirstUseEver);
        if (ImGui::Begin(title.c_str(), &open))
            mode->RenderPanel(ctx);
        ImGui::End();

        if (!open)
            mode->SetActive(false);
    }
}

std::string DebugModeBar::PanelWindowName(const IDebugMode &mode) {
    return std::string(mode.GetIcon()) + "  " + mode.GetName() + " Debug###DebugMode_" + mode.GetName();
}
