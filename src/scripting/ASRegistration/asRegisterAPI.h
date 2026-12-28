/**
 * @file asRegisterAPI.h
 * @brief Registers the whole engine API for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include "ECS/World.h"
#include "audio/AudioSystem.h"
#include "core/platform/Input.h"
#include "core/platform/Window.h"
#include "scene/SceneManager.h"

/**
 * @brief Calls every asRegister*::Register in the right order (types first, then functions that use them)
 */
namespace asRegisterAPI {
    void RegisterAll(ECSWorld *world, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager,
                     Window *window);
}
