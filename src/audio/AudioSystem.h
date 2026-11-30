#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include <AL/al.h>
#include <AL/alc.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "core/EventBus.h"
#include "ECS/World.h"
#include "ECS/components/Camera.h"
#include "ECS/components/Transform.h"


ALuint LoadSoundFromDisk(const std::string &path);

static void SetListenerTransform(const c_Transform &transform, const c_CameraOrientation &orien) {
    alListener3f(AL_POSITION, transform.position.x, transform.position.y, transform.position.z);
    alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);

    const glm::vec3 forward = orien.GetFront();
    const glm::vec3 up = orien.GetUp();
    const float orientation[6] = {forward.x, forward.y, forward.z, up.x, up.y, up.z};
    alListenerfv(AL_ORIENTATION, orientation);
}

class AudioSystem {
    ALCdevice *m_device = nullptr;
    ALCcontext *m_context = nullptr;

    std::unordered_map<std::string, ALuint> m_bufferCache;

    std::vector<ALuint> m_oneShotSources;

    ECSWorld *m_world = nullptr;

    SubscriberID m_onPlayID{};
    SubscriberID m_onStopID{};

    entt::scoped_connection m_onSourceDestroyed{};

public:
    bool Init(ECSWorld *world);
    void Update();
    void OnSourceDestroyed(entt::entity entity) const;
    void Shutdown();

    ALuint LoadBuffer(const std::string &path);

    void PlayOneShot(const std::string &path, float volume = 1.0f, float pitch = 1.0f);

private:
    static void SyncListeners(ECSWorld *ecs);

    void SyncSources(ECSWorld *ecs);

    void CleanUpOneShot();
};