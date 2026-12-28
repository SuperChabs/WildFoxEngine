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
}
