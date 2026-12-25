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

    static EditorSettings Load();
    void Save() const;
};
