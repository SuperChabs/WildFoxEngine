/**
 * @file uiTransformPanel.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 28.12.26
 */

#include "uiTransformPanel.h"

#include "ECS/components/UI.h"
#include "UI/style/EditorStyle.h"

void uiTransformPanel::Render(ECSWorld *ecs, const entt::entity entity) {
    if (!ecs->HasComponent<c_UITransform>(entity)) return;
    if (!EditorStyle::ComponentHeader("UI Transform", ImGuiTreeNodeFlags_DefaultOpen)) return;

    auto &transform = ecs->GetComponent<c_UITransform>(entity);

    ImGui::Text("Position");
    ImGui::DragFloat2("##Pos", &transform.position[0], 0.1f, 0.0f, 1.0f);

    ImGui::Spacing();
    ImGui::Separator();

    ImGui::Text("Size");
    ImGui::DragFloat2("##Size", &transform.size[0], 0.1f, 0.0f, 1.0f);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Text("Anchor");
    ImGui::DragFloat2("##Anch", &transform.anchor[0], 0.1f, 0.0f, 1.0f);

    ImGui::Spacing();
    ImGui::Separator();

    ImGui::Text("Pivot");
    ImGui::DragFloat2("##Piv", &transform.pivot[0], 0.1f, 0.0f, 1.0f);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Text("Keep Aspect");
    ImGui::Checkbox("##Asp", &transform.keepAspect);
}
