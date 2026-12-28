/**
 * @file asRegisterCommands.h
 * @brief Engine commands that call into scripts (trigger callbacks)
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include "ECS/World.h"

/**
 * @brief OnTriggerEnter / OnTriggerExit commands that call the matching script functions
 */
namespace asRegisterCommands {
    void Register(ECSWorld *world);
}
