/**
 * @file asRegisterTypes.h
 * @brief Registration of vec2/vec3/vec4 and component types for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

/**
 * @brief vec2/vec3/vec4 value types and Transform, CameraOrientation, Tag, Visibility, RigidBody reference types.
 * Must be registered before anything that uses these types.
 */
namespace asRegisterTypes {
    void Register(asIScriptEngine *engine);
}
