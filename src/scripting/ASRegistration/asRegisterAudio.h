/**
 * @file asRegisterAudio.h
 * @brief Registration of audio functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <angelscript.h>

#include "audio/AudioSystem.h"
#include "ECS/World.h"

/**
 * @brief PlayOneShot, PlaySound, StopSound
 */
namespace asRegisterAudio {
    void Register(asIScriptEngine *engine, AudioSystem *audioSystem, ECSWorld *world);
}
