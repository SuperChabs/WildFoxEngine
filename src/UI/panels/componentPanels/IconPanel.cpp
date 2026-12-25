#include "IconPanel.h"

#include <imgui.h>

#include "ECS/components/Icon.h"
#include "UI/style/EditorStyle.h"

void IconPanel::Render(ECSWorld *ecs, entt::entity entity) {
    if (!ecs->HasComponent<c_Icon>(entity)) return;
    if (!EditorStyle::ComponentHeader("Icon")) return;

    auto &icon = ecs->GetComponent<c_Icon>(entity);

    ImGui::Text("Icon Texture Path:");
    ImGui::TextWrapped("%s", icon.iconTexturePath.c_str());

    ImGui::Spacing();

    ImGui::Text("Scale");
    ImGui::DragFloat("##IconScale", &icon.scale, 0.01f, 0.1f, 5.0f);

    ImGui::Spacing();

    ImGui::Checkbox("Billboard Mode", &icon.billboardMode);
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("Always face the camera");

    ImGui::Spacing();

    if (ImGui::Button("Reload Texture", ImVec2(-1, 0)))
        icon.textureID = 0;
}
