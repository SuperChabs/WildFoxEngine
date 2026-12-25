#include "ASRegisterAPI.h"

#include <scriptstdstring.h>

#include "ASLogging.h"
#include "ASRegisterAudio.h"
#include "ASRegisterCommands.h"
#include "ASRegisterECS.h"
#include "ASRegisterInput.h"
#include "ASRegisterMath.h"
#include "ASRegisterScene.h"
#include "ASRegisterTypes.h"
#include "ASRegisterPhysics.h"
#include "scripting/ASState.h"

void ASRegisterAPI::RegisterAll(ECSWorld *ecs, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager) {
    asIScriptEngine *engine = ASState::Get();

    RegisterStdString(engine);

    RegisterTypes(engine);
    RegisterCommands(ecs);
    RegisterECS(engine, ecs);
    RegisterInput(engine, input);
    RegisterMath(engine);
    RegisterAudio(engine, audioSystem, ecs);
    RegisterScene(engine, sceneManager);
    RegisterLogging(engine);
    RegisterPhysics(engine, ecs);
}