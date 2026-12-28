/**
 * @file asRegisterECS.h
 * @brief Registration of entities and component getters for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

#include "ECS/World.h"

/**
 * @brief Entity functions (create, destroy, find) and Get<Component>(entity) getters.
 * Component types must be registered before (asRegisterTypes, asRegisterUI).
 */
namespace asRegisterECS {
    void Register(asIScriptEngine *engine, ECSWorld *world);
}
