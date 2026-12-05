#pragma once


#include "ECS/World.h"

class TransformPanel {
public:
    void Render(ECSWorld *ecs, entt::entity entity);
};