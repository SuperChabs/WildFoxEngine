#include "TransformPanel.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>

#include "ECS/components/Transform.h"
#include "UI/style/EditorStyle.h"

void TransformPanel::Render(ECSWorld *ecs, entt::entity entity) {
    if (!ecs->HasComponent<c_Transform>(entity)) return;
    if (!EditorStyle::ComponentHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) return;

    auto &transform = ecs->GetComponent<c_Transform>(entity);

    ImGui::Text("Position");
    ImGui::DragFloat3("##Pos", &transform.position[0], 0.1f);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Rotation");
    if (ImGui::DragFloat3("##Rot", &transform.eulerHint[0], 1.0f))
        transform.rotation = glm::quat(glm::radians(transform.eulerHint));

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Scale");
    ImGui::DragFloat3("##Scale", &transform.scale[0], 0.1f);
}
