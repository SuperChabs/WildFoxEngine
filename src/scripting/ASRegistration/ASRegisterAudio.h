#pragma once

#include <angelscript.h>
#include <string>

#include "../../audio/AudioSystem.h"
#include "core/logging/Logger.h"
#include "ASMakro.h"
#include "ECS/components/Audio.h"

inline void PlayOneShot(AudioSystem *audioSystem, const std::string &path, float volume, float pitch) {
    if (!audioSystem) return;
    audioSystem->PlayOneShot(path, volume, pitch);
}

inline void PlaySound(ECSWorld *world, const entt::entity e) {
    if (!world) return;
    if (world->HasComponent<c_AudioSource>(e)) {
        auto &audio = world->GetComponent<c_AudioSource>(e);

        audio.request = AudioRequest::PLAY;
    }
}

inline void StopSound(ECSWorld *world, const entt::entity e) {
    if (!world) return;
    if (world->HasComponent<c_AudioSource>(e)) {
        auto &audio = world->GetComponent<c_AudioSource>(e);

        audio.request = AudioRequest::STOP;
    }
}

inline void RegisterAudio(asIScriptEngine *engine, AudioSystem *audioSystem, ECSWorld *world) {
    int r;

    r = engine->RegisterGlobalFunction(
        "void PlayOneShot(const string &in, float volume = 1.0f, float pitch = 1.0f)",
        asFUNCTIONPR(PlayOneShot, (AudioSystem *, const std::string &, float, float), void),
        asCALL_CDECL_OBJFIRST, audioSystem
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