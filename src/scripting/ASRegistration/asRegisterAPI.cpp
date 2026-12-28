/**
 * @file asRegisterAPI.cpp
 * @brief Registers the whole engine API for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterAPI.h"

#include <scriptstdstring.h>

#include "asRegisterAudio.h"
#include "asRegisterCommands.h"
#include "asRegisterECS.h"
#include "asRegisterInput.h"
#include "asRegisterLogging.h"
#include "asRegisterMath.h"
#include "asRegisterPhysics.h"
#include "asRegisterScene.h"
#include "asRegisterTypes.h"
#include "asRegisterUI.h"
#include "asScriptError.h"
#include "core/EventBus.h"
#include "core/Events.h"
#include "scripting/ASState.h"

namespace {
    SubscriberID s_onPlayID{};
}

void asRegisterAPI::RegisterAll(ECSWorld *world, Input *input, AudioSystem *audioSystem, SceneManager *sceneManager,
                                Window *window) {
    asIScriptEngine *engine = ASState::Get();

    RegisterStdString(engine);

    asRegisterTypes::Register(engine);
    asRegisterUI::Register(engine);

    asRegisterCommands::Register(world);
    asRegisterECS::Register(engine, world);
    asRegisterInput::Register(engine, input, window);
    asRegisterMath::Register(engine);
    asRegisterAudio::Register(engine, audioSystem, world);
    asRegisterScene::Register(engine, sceneManager);
    asRegisterLogging::Register(engine);
    asRegisterPhysics::Register(engine, world);

    s_onPlayID = GetEventBus().Subscribe(Events::PlayModeStarted, [](const std::any &) {
        asScriptError::ResetReported();
    });
}
