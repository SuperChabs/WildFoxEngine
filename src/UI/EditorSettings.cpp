/**
 * @file EditorSettings.cpp
 * @brief Per-user editor state kept between launches (editor.json in the project root)
 *
 * @date 23.12.26
 */

#include "EditorSettings.h"

#include <fstream>

#include <nlohmann/json.hpp>

#include "core/FilePath.h"
#include "core/logging/Logger.h"

namespace {
    constexpr auto SettingsFile = "editor.json";
}

EditorSettings EditorSettings::Load() {
    EditorSettings settings;

    std::ifstream file(FilePath::RelativeToAbsolute(SettingsFile));
    if (!file.is_open())
        return settings;

    const auto json = nlohmann::json::parse(file, nullptr, false);
    if (json.is_discarded()) {
        Logger::Log(LogLevel::WARNING, "EditorSettings: editor.json is corrupted, using defaults");
        return settings;
    }

    settings.lastScene     = json.value("lastScene", "");
    settings.multiViewport = json.value("multiViewport", false);

    return settings;
}

void EditorSettings::Save() const {
    std::ofstream file(FilePath::RelativeToAbsolute(SettingsFile));
    if (!file.is_open()) {
        Logger::Log(LogLevel::WARNING, "EditorSettings: cannot write editor.json");
        return;
    }

    const nlohmann::json json = {
        {"lastScene",     lastScene},
        {"multiViewport", multiViewport}
    };

    file << json.dump(4);
}
