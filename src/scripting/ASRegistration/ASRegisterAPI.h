#pragma once

#include <angelscript.h>
#include <scriptbuilder.h>
#include <scriptstdstring.h>

#include "ECS/World.h"
#include "../../core/platform/Input.h"


#include "../../audio/AudioSystem.h"
#include "ASMakro.h"
#include "scene/SceneManager.h"

class ASRegisterAPI {
public:
    static void RegisterAll(ECSWorld *ecs, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager);
};