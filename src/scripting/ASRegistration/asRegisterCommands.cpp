/**
 * @file asRegisterCommands.cpp
 * @brief Engine commands that call into scripts (trigger callbacks)
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterCommands.h"

#include <angelscript.h>
#include <entt/entt.hpp>

#include <string>
#include <variant>

#include "core/CommandManager.h"
#include "core/logging/Logger.h"
#include "ECS/components/Script.h"

namespace {
    void DispatchTrigger(ECSWorld *world, const std::string &fnDecl, const entt::entity a, const entt::entity b) {
        auto tryCall = [&](const entt::entity self, const entt::entity other) {
            // entities without a script (or without this callback) are normal, not an error
            if (!world->IsValid(self) || !world->HasComponent<c_Script>(self)) return;

            auto &script = world->GetComponent<c_Script>(self);
            if (!script.loaded || !script.ctx || !script.module) return;

            asIScriptFunction *fn = script.module->GetFunctionByDecl(fnDecl.c_str());
            if (!fn) return;

            script.ctx->Prepare(fn);
            script.ctx->SetArgQWord(0, static_cast<asQWORD>(other));

            if (script.ctx->Execute() == asEXECUTION_EXCEPTION)
                Logger::Log(LogLevel::ERROR, "[Script] " + fnDecl + " threw: " +
                                             std::string(script.ctx->GetExceptionString()));
        };

        tryCall(a, b);
        tryCall(b, a);
    }
}

void asRegisterCommands::Register(ECSWorld *world) {
    CommandManager::RegisterCommand("OnTriggerEnter", [world](const CommandArgs &args) {
        const auto a = std::get<entt::entity>(args[0]);
        const auto b = std::get<entt::entity>(args[1]);
        DispatchTrigger(world, "void OnTriggerEnter(uint64)", a, b);
    });

    CommandManager::RegisterCommand("OnTriggerExit", [world](const CommandArgs &args) {
        const auto a = std::get<entt::entity>(args[0]);
        const auto b = std::get<entt::entity>(args[1]);
        DispatchTrigger(world, "void OnTriggerExit(uint64)", a, b);
    });
}
