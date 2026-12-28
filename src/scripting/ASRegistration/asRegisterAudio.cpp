/**
 * @file asRegisterAudio.cpp
 * @brief Registration of audio functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterAudio.h"

#include <string>

#include "ASMakro.h"
#include "asScriptError.h"
#include "ECS/components/Audio.h"

namespace {
    c_AudioSource *GetAudioSource(ECSWorld *world, const entt::entity e, const char *function) {
        const std::string entity = "entity " + std::to_string(static_cast<unsigned int>(e));

        if (!world->IsValid(e)) {
            asScriptError::Report(function, entity + " is not valid");
            return nullptr;
        }

        if (!world->HasComponent<c_AudioSource>(e)) {
            asScriptError::Report(function, entity + " has no AudioSource component");
            return nullptr;
        }

        return &world->GetComponent<c_AudioSource>(e);
    }

    void PlayOneShot(AudioSystem *audioSystem, const std::string &path, const float volume, const float pitch) {
        if (!audioSystem) {
            asScriptError::Report("PlayOneShot", "audio system is not available, '" + path + "' not played");
            return;
        }

        audioSystem->PlayOneShot(path, volume, pitch);
    }

    void PlaySound(ECSWorld *world, const entt::entity e) {
        if (auto *audio = GetAudioSource(world, e, "PlaySound"))
            audio->request = AudioRequest::PLAY;
    }

    void StopSound(ECSWorld *world, const entt::entity e) {
        if (auto *audio = GetAudioSource(world, e, "StopSound"))
            audio->request = AudioRequest::STOP;
    }
}

void asRegisterAudio::Register(asIScriptEngine *engine, AudioSystem *audioSystem, ECSWorld *world) {
    int r;

    r = engine->RegisterGlobalFunction(
        "void PlayOneShot(const string &in, float volume = 1.0f, float pitch = 1.0f)",
        asFUNCTIONPR(PlayOneShot, (AudioSystem *, const std::string &, float, float), void),
        asCALL_CDECL_OBJFIRST,
        audioSystem
    );
    AS_CHECK(r, "PlayOneShot");

    r = engine->RegisterGlobalFunction(
        "void PlaySound(uint64 e)",
        asFUNCTIONPR(PlaySound, (ECSWorld *, entt::entity), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "PlaySound");

    r = engine->RegisterGlobalFunction(
        "void StopSound(uint64 e)",
        asFUNCTIONPR(StopSound, (ECSWorld *, entt::entity), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "StopSound");
}
