/**
 * @file RenderDebugMode.h
 * @brief Wireframe + editor post-processing toggles
 *
 * @date 23.12.26
 */

#pragma once

#include "IDebugMode.h"

class RenderDebugMode : public IDebugMode {
    bool m_wireframe   = true;
    bool m_postProcess = true;

public:
    [[nodiscard]] const char *GetIcon() const override;
    [[nodiscard]] const char *GetName() const override { return "Render"; }

    void RenderPanel(const EditorContext &ctx) override;

protected:
    void OnEnable() override;
    void OnDisable() override;

private:
    void Apply(bool wireframe, bool postProcess) const;
};
