/**
 * @file asRegisterInput.h
 * @brief Registration of keyboard, mouse and cursor functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

#include "core/platform/Input.h"
#include "core/platform/Window.h"

/**
 * @brief Key and CursorMode enums, IsKey*, GetMouseDelta, SetCursorMode
 */
namespace asRegisterInput {
    void Register(asIScriptEngine *engine, Input *input, Window *window);
}
