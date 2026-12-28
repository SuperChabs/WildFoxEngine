/**
 * @file EditorSettings.h
 * @brief Per-user editor state kept between launches (editor.json in the project root)
 *
 * @date 23.12.26
 */

#pragma once

#include <string>

struct EditorSettings {
    std::string lastScene;

    // ImGui multi-viewports: popups and undocked panels become separate OS windows.
    // Off by default: tiling WMs (Hyprland, i3, ...) and Wayland move or refocus those
    // windows, so popups (color picker, Add Component) close as soon as the mouse moves.
    // Read once at startup.
    bool multiViewport = false;

    static EditorSettings Load();
    void Save() const;
};
