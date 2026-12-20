
/**
 * @file EditorEngine.h
 * @brief
 *
 * @author SuperChabs
 * @date 20.12.26
 */

#pragma once

#include "UI/UIModule.h"
#include "engine/Engine.h"

/**
 * @brief
 */
class EditorEngine : public Engine {
    UIModule *m_uiModule{};

public:
    EditorEngine(const int w, const int h, const char *title) : Engine(w, h, title) {}

protected:
    bool OnInitializeHeir() override;

    void OnRender() override;
};
