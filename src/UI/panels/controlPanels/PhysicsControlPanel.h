#pragma once

#include "../../../rendering/systems/PhysicsDebugRenderSystem.h"
#include "ECS/components/Joint.h"
#include "physics/PhysicsModule.h"

class PhysicsControlPanel {
    bool m_showOpenJointDialog = false;
    entt::entity m_selectedFirst = entt::null;
    entt::entity m_selectedSecond = entt::null;
    JointType m_selectedType = JointType::NONE;

public:
    void Render(ECSWorld *world, PhysicsModule *physicsModule);

private:
    void RenderOnCreateJoint(ECSWorld *world);

    static void RenderEntityNode(ECSWorld *world, entt::entity &e, entt::entity &selected);
    void RenderJointTypePopUp();
};
