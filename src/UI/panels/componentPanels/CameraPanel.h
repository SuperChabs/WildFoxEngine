#pragma once

#include "ECS/World.h"

class CameraPanel {
public:
    static void Render(ECSWorld *ecs, entt::entity entity);
};