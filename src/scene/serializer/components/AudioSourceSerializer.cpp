#include "AudioSourceSerializer.h"

#include "ECS/components/Audio.h"

json AudioSourceSerializer::Serialize(ECSWorld *world, entt::entity entity) {
    if (!world->HasComponent<c_AudioSource>(entity))
        return json::object();

    auto &audio = world->GetComponent<c_AudioSource>(entity);
    return json{
        {"path", audio.path},
        {"volume", audio.volume},
        {"pitch", audio.pitch},
        {"loop", audio.loop},
        {"spatical", audio.spatical},
        {"playOnStart", audio.playOnStart},
        {"minDistance", audio.minDistance},
        {"maxDistance", audio.maxDistance},
        {"rolloff", audio.rolloff}
    };
}

entt::entity AudioSourceSerializer::Deserialize(DeserializeContext &dcx, entt::entity entity, const json &data) {
    auto &audio = dcx.world->AddComponent<c_AudioSource>(entity);
    audio.path = data.value("path", "");
    audio.volume = data.value("volume", 1.0f);
    audio.pitch = data.value("pitch", 1.0f);
    audio.loop = data.value("loop", false);
    audio.spatical = data.value("spatical", true);
    audio.playOnStart = data.value("playOnStart", false);
    audio.minDistance = data.value("minDistance", 1.0f);
    audio.maxDistance = data.value("maxDistance", 50.0f);
    audio.rolloff = data.value("rolloff", 1.0f);

    return entity;
}

bool AudioSourceSerializer::CanSerialize(ECSWorld *world, entt::entity entity) const {
    return world->HasComponent<c_AudioSource>(entity);
}