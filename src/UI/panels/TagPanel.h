#pragma once

#include "ECS/World.h"

class TagPanel {
public:
    void Render(ECSWorld *ecs, entt::entity entity);
};