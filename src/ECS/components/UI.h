#pragma once

#include <glm/glm.hpp>

struct c_UITransform {
    glm::vec2 position = {0.0f, 0.0f};
    glm::vec2 size     = {0.5f, 0.5f};

    glm::vec2 anchor   = {0.0f, 0.0f};
    glm::vec2 pivot    = {0.0f, 0.0f};

    bool keepAspect = true;

    [[nodiscard]] glm::vec2 GetSizeOnScreen(const int wndWidth, const int wndHeight) const {
        if (!keepAspect)
            return {size.x, size.y};

        const float pixelRatio = static_cast<float>(wndHeight) / static_cast<float>(wndWidth);

        return {size.x * pixelRatio, size.y};
    }

    [[nodiscard]] glm::vec2 GetPosOnScreen(const int wndWidth, const int wndHeight) const {
        const glm::vec2 screenElementSize = GetSizeOnScreen(wndWidth, wndHeight);
        const glm::vec2 pivotPos   = anchor + position;

        return pivotPos - pivot * screenElementSize;
    }
};

struct c_UIRect {
    glm::vec4 color = {0.1f, 0.2f, 0.3f, 1.0f};
};