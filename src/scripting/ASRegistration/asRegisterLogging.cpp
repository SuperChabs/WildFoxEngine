/**
 * @file asRegisterLogging.cpp
 * @brief Registration of Log() for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterLogging.h"

#include <string>

#include "ASMakro.h"
#include "core/logging/Logger.h"

namespace {
    void ScriptLog(const std::string &message) {
        Logger::Log(LogLevel::SCRIPT, message);
    }
}

void asRegisterLogging::Register(asIScriptEngine *engine) {
    const int r = engine->RegisterGlobalFunction(
        "void Log(const string &in message)",
        asFUNCTIONPR(ScriptLog, (const std::string &), void),
        asCALL_CDECL
    );
    AS_CHECK(r, "Log");
}
