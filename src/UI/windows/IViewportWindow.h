#pragma once

#include <algorithm>

#include <imgui.h>

class IViewportWindow {
protected:
    bool isOpen = true;
    bool isVisible = true;
    ImVec2 viewportSize = {0, 0};
    ImVec2 viewportPos = {0, 0};
    bool isHovered = false;
    bool isFocused = true;

public:
    virtual ~IViewportWindow() = default;

    bool IsOpen() const { return isOpen; }

    /// @brief false while the window is closed or hidden behind another tab: no need to render into it
    bool IsVisible() const { return isOpen && isVisible; }

    ImVec2 GetViewportSize() const {
        return ImVec2(
            std::max(viewportSize.x, 1.0f),
            std::max(viewportSize.y, 1.0f)
        );
    }

    ImVec2 GetViewportPos() const { return viewportPos; }
    bool IsHovered() const { return isHovered; }
    bool IsFocused() const { return isFocused; }

    void SetOpen(const bool open) { isOpen = open; }

protected:
    static constexpr ImGuiWindowFlags ViewportFlags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
};