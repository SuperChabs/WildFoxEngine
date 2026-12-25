#pragma once

#include <angelscript.h>
#include <string>

#include "ASMakro.h"
#include "core/logging/Logger.h"

inline void ScriptLog(const std::string &msg) { Logger::Log(LogLevel::SCRIPT, msg); }

inline void RegisterLogging(asIScriptEngine *engine) {
    int r = engine->RegisterGlobalFunction(
        "void Log(string massage)",
        asFUNCTIONPR(ScriptLog, (const std::string &), void),
        asCALL_CDECL);
    AS_CHECK(r, "Log");
}