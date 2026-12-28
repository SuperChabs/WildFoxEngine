/**
 * @file asRegisterScene.h
 * @brief Registration of scene functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

#include "scene/SceneManager.h"

/**
 * @brief LoadScene
 */
namespace asRegisterScene {
    void Register(asIScriptEngine *engine, SceneManager *sceneManager);
}
