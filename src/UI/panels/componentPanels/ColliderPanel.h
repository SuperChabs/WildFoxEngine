#pragma once

#include "ECS/World.h"

class ColliderPanel {
public:
    void Render(ECSWorld *ecs, entt::entity entity);
};