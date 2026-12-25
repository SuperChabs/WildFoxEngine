/**
 * @file PhysicsDebugMode.h
 * @brief Collider visualisation + physics controls
 *
 * @date 23.12.26
 */

#pragma once

#include "IDebugMode.h"
#include "UI/panels/controlPanels/PhysicsControlPanel.h"

class PhysicsDebugMode : public IDebugMode {
    bool                m_drawColliders = true;
    PhysicsControlPanel m_controls;

public:
    [[nodiscard]] const char *GetIcon() const override;
    [[nodiscard]] const char *GetName() const override { return "Physics"; }

    void RenderPanel(const EditorContext &ctx) override;

protected:
    void OnEnable() override;
    void OnDisable() override;
};
