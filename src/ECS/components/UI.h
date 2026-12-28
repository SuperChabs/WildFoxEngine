#pragma once

#include <glm/glm.hpp>

struct c_UIRect {
    glm::vec4 color    = {0.1f, 0.2f, 0.3f, 1.0f};
    glm::vec2 position = {0.5f, 0.5f};
    glm::vec2 size     = {0.5f, 0.5f};
};