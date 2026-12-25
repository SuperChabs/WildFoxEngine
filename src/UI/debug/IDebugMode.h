/**
 * @file IDebugMode.h
 * @brief A specialised debug view toggled from the editor's left bar
 *
 * A mode turns its visualisation on in OnEnable, off in OnDisable, and draws
 * its settings panel while active. To add one (AI paths, ...): derive from
 * IDebugMode and register it in DebugModeBar's constructor.
 *
 * @date 23.12.26
 */

#pragma once

struct EditorContext;

class IDebugMode {
    bool m_active = false;

public:
    virtual ~IDebugMode() = default;

    [[nodiscard]] virtual const char *GetIcon() const = 0;
    [[nodiscard]] virtual const char *GetName() const = 0;

    virtual void RenderPanel(const EditorContext &ctx) = 0;

    [[nodiscard]] bool IsActive() const { return m_active; }

    void SetActive(const bool active) {
        if (active == m_active) return;

        m_active = active;
        active ? OnEnable() : OnDisable();
    }

protected:
    virtual void OnEnable() {}
    virtual void OnDisable() {}
};
