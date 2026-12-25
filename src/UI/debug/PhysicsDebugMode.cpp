/**
 * @file PhysicsDebugMode.cpp
 * @brief Collider visualisation + physics controls
 *
 * @date 23.12.26
 */

#include "PhysicsDebugMode.h"

#include <imgui.h>

#include "UI/EditorContext.h"
#include "UI/style/EditorStyle.h"
#include "core/CommandManager.h"

const char *PhysicsDebugMode::GetIcon() const {
    return ICON_PX_ZAP;
}

void PhysicsDebugMode::RenderPanel(const EditorContext &ctx) {
    ImGui::SeparatorText("Visualisation");

    if (ImGui::Checkbox("Draw Colliders", &m_drawColliders))
        CommandManager::ExecuteCommand("setDebugPhysicsRender", {m_drawColliders});

    ImGui::SeparatorText("Simulation");

    m_controls.Render(ctx.ecs, ctx.physicsModule);
}

void PhysicsDebugMode::OnEnable() {
    CommandManager::ExecuteCommand("setDebugPhysicsRender", {m_drawColliders});
}

void PhysicsDebugMode::OnDisable() {
    CommandManager::ExecuteCommand("setDebugPhysicsRender", {false});
}
