/**
 * @file asScriptError.cpp
 * @brief Errors made by scripts at runtime
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asScriptError.h"

#include <angelscript.h>

#include <unordered_set>

#include "core/logging/Logger.h"

namespace {
    std::unordered_set<std::string> s_reported;

    std::string ScriptLocation() {
        asIScriptContext *ctx = asGetActiveContext();
        if (!ctx) return "";

        const char *section = nullptr;
        const int   line    = ctx->GetLineNumber(0, nullptr, &section);

        return std::string(section ? section : "?") + ":" + std::to_string(line) + " ";
    }
}

void asScriptError::Report(const std::string &function, const std::string &message) {
    const std::string text = ScriptLocation() + function + ": " + message;

    if (!s_reported.insert(text).second) return;

    Logger::Log(LogLevel::ERROR, "[Script] " + text);
}

void asScriptError::ResetReported() {
    s_reported.clear();
}
