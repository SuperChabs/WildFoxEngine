/**
 * @file asRegisterMath.h
 * @brief Registration of math functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

/**
 * @brief abs/min/max/clamp, trigonometry, lerp and vec2/vec3/vec4 functions.
 * vec types must be registered before (asRegisterTypes).
 */
namespace asRegisterMath {
    void Register(asIScriptEngine *engine);
}
