/**
 * @file asRegisterLogging.h
 * @brief Registration of Log() for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

/**
 * @brief Log(string) that writes to the engine log with the SCRIPT level
 */
namespace asRegisterLogging {
    void Register(asIScriptEngine *engine);
}
