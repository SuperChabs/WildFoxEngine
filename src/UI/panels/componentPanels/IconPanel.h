#pragma once

#include "ECS/World.h"

class IconPanel {
public:
    void Render(ECSWorld *ecs, entt::entity entity);
};