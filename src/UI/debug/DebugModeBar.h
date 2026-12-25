/**
 * @file DebugModeBar.h
 * @brief Vertical icon bar on the left of the editor that toggles debug modes
 *
 * @date 23.12.26
 */

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "IDebugMode.h"

class DebugModeBar {
    std::vector<std::unique_ptr<IDebugMode>> m_modes;

public:
    static constexpr float Width = 44.0f;

    DebugModeBar();

    void RenderBar();
    void RenderPanels(const EditorContext &ctx);

    /// @brief Window name of a mode's panel, used to dock it in the default layout
    [[nodiscard]] static std::string PanelWindowName(const IDebugMode &mode);

    [[nodiscard]] const std::vector<std::unique_ptr<IDebugMode>> &GetModes() const { return m_modes; }

private:
    template<typename T>
    void Add() { m_modes.push_back(std::make_unique<T>()); }
};
