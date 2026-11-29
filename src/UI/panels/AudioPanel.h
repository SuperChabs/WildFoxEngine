#pragma once

#include <imgui.h>

#include "ECS/World.h"
#include "ECS/components/Components.h"

class AudioPanel {
    std::string m_pathBuffer;

public:
    void Render(ECSWorld *ecs, entt::entity entity);

private:
    void RenderSource(ECSWorld *ecs, entt::entity entity);
    static void RenderOpenFileDialog(const std::string &name, std::string &path);
};