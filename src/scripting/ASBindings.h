#pragma once

#include "ECS/World.h"
#include "../audio/AudioSystem.h"
#include "../core/platform/Input.h"
#include "scripting/ASState.h"
#include "scripting/ASRegistration/asRegisterAPI.h"

inline void InitAS(ECSWorld *ecs, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager, Window *window) {
    ASState::Get();
    asRegisterAPI::RegisterAll(ecs, input, audioSystem, sceneManager, window);
}

inline void ShutdownAS() {
    ASState::Shutdown();
}