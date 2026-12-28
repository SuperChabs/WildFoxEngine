#include "UIRectPanel.h"

#include <imgui.h>

#include "ECS/components/UI.h"
#include "UI/style/EditorStyle.h"

void UIRectPanel::Render(ECSWorld *ecs, const entt::entity entity) {
    if (!ecs->HasComponent<c_UIRect>(entity)) return;
    if (!EditorStyle::ComponentHeader("UI Rect", ImGuiTreeNodeFlags_DefaultOpen)) return;

    auto &rect = ecs->GetComponent<c_UIRect>(entity);

    ImGui::Text("Color");
    ImGui::ColorEdit4("##UIRectColor", &rect.color.x);

    ImGui::Spacing();

    ImGui::Text("Position");
    ImGui::DragFloat2("##UIRectPosition", &rect.position.x, 0.001f, -1.0f, 2.0f, "%.3f");
    ImGui::SetItemTooltip("Top-left corner, 0..1 of the screen (y goes down)");

    ImGui::Text("Size");
    ImGui::DragFloat2("##UIRectSize", &rect.size.x, 0.001f, 0.001f, 2.0f, "%.3f");
}
