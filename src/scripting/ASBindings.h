#pragma once

#include "ECS/World.h"
#include "../audio/AudioSystem.h"
#include "../core/platform/Input.h"
#include "scripting/ASState.h"
#include "scripting/ASRegistration/ASRegisterAPI.h"

inline void InitAS(ECSWorld *ecs, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager) {
    ASState::Get();
    ASRegisterAPI::RegisterAll(ecs, input, audioSystem, sceneManager);
}

inline void ShutdownAS() {
    ASState::Shutdown();
}