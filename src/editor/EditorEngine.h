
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
    bool OnStart() override { return true; }

    bool LoadGameScene(const std::string &name) override;

    void OnRender() override;
};
