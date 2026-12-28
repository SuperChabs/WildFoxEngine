/**
 * @file asRegisterUI.h
 * @brief Registration of game UI for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

/**
 * @brief UIRect reference type. vec2/vec4 must be registered before (asRegisterTypes).
 */
namespace asRegisterUI {
    void Register(asIScriptEngine *engine);

    namespace types {
        void RegisterUITransform(asIScriptEngine *engine);
        void RegisterUIRect(asIScriptEngine *engine);
    }
}
