#pragma once

#include "ECS/World.h"

class uiTransformPanel {
public:
    static void Render(ECSWorld *ecs, entt::entity entity);
};
