/**
 * @file asRegisterPhysics.h
 * @brief Registration of physics functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

#include "ECS/World.h"

/**
 * @brief AddImpulse and other physics helpers
 */
namespace asRegisterPhysics {
    void Register(asIScriptEngine *engine, ECSWorld *world);
}
