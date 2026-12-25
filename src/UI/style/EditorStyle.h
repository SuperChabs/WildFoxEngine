/**
 * @file EditorStyle.h
 * @brief Editor theme, fonts and small styled widgets
 *
 * @date 23.12.26
 */

#pragma once

#include <imgui.h>

#include "IconsPixelarticons.h"

namespace EditorStyle {
    constexpr ImVec4 Bg0 = ImVec4(0.09f, 0.06f, 0.05f, 1.00f);
    constexpr ImVec4 Bg1 = ImVec4(0.13f, 0.09f, 0.07f, 1.00f);
    constexpr ImVec4 Bg2 = ImVec4(0.18f, 0.12f, 0.09f, 1.00f);
    constexpr ImVec4 Bg3 = ImVec4(0.24f, 0.16f, 0.12f, 1.00f);
    constexpr ImVec4 Bg4 = ImVec4(0.29f, 0.20f, 0.15f, 1.00f);

    constexpr ImVec4 Cream    = ImVec4(0.98f, 0.92f, 0.82f, 1.00f);
    constexpr ImVec4 CreamDim = ImVec4(0.72f, 0.66f, 0.58f, 1.00f);

    constexpr ImVec4 Fox   = ImVec4(0.86f, 0.38f, 0.12f, 1.00f);
    constexpr ImVec4 FoxHi = ImVec4(0.98f, 0.52f, 0.20f, 1.00f);
    constexpr ImVec4 FoxLo = ImVec4(0.62f, 0.26f, 0.08f, 1.00f);

    constexpr ImVec4 Border   = ImVec4(0.32f, 0.18f, 0.11f, 0.85f);
    constexpr ImVec4 BorderHi = ImVec4(0.50f, 0.28f, 0.18f, 0.95f);

    constexpr ImVec4 Success = ImVec4(0.45f, 0.85f, 0.45f, 1.00f);
    constexpr ImVec4 Warning = ImVec4(1.00f, 0.80f, 0.30f, 1.00f);
    constexpr ImVec4 Error   = ImVec4(1.00f, 0.40f, 0.40f, 1.00f);

    constexpr float FontSize = 16.0f;

    /// Pixelarticons are drawn on a 24x24 grid: only 24 px keeps every pixel sharp
    constexpr float IconSize    = 24.0f;
    constexpr float IconOffsetY = 6.0f;

    void ApplyTheme();
    void LoadFonts();

    ImFont *MonoFont();

    /// @brief Primary action button (fox orange)
    bool AccentButton(const char *label, const ImVec2 &size = {0, 0});

    /// @brief Square icon button that stays highlighted while active
    bool ToggleButton(const char *label, bool active, const ImVec2 &size = {0, 0});

    /// @brief Inspector component header; with remove != nullptr it gets a ⋮ menu (also on right click)
    bool ComponentHeader(const char *label, ImGuiTreeNodeFlags flags = 0, bool *remove = nullptr);
}
