#pragma once

#include "ECS/World.h"

class UIRectPanel {
public:
    static void Render(ECSWorld *ecs, entt::entity entity);
};
