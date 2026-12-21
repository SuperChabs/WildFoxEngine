#include "AudioSystem.h"

#include <sndfile.h>
#include <entt/entt.hpp>

#include "ECS/components/Audio.h"
#include "core/EventBus.h"
#include "core/Events.h"
#include "core/FilePath.h"
#include "core/logging/Logger.h"

bool AudioSystem::Init(ECSWorld *world) {
    m_device = alcOpenDevice(nullptr);
    if (!m_device) return false;

    m_context = alcCreateContext(m_device, nullptr);
    if (!alcMakeContextCurrent(m_context)) return false;

    alListener3f(AL_POSITION, 0, 0, 0);
    alListener3f(AL_VELOCITY, 0, 0, 0);
    alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);

    m_world = world;

    m_onPlayID = GetEventBus().Subscribe(Events::PlayModeStarted, [this](const std::any &) {
        m_world->Each<c_AudioSource>([](entt::entity, c_AudioSource &audio) {
            if (audio.playOnStart)
                audio.request = AudioRequest::PLAY;
        });
    });

    m_onStopID = GetEventBus().Subscribe(Events::PlayModeStopped, [this](const std::any &) {
        m_world->Each<c_AudioSource>([](entt::entity, c_AudioSource &audio) {
            audio.request = AudioRequest::STOP;
        });
    });

    m_onSourceDestroyed = m_world->OnDestroy<c_AudioSource, &AudioSystem::OnSourceDestroyed>(*this);

    return true;
}

void AudioSystem::Update() {
    SyncListeners(m_world);
    SyncSources(m_world);
    CleanUpOneShot();
}

void AudioSystem::OnSourceDestroyed(const entt::entity entity) const {
    const auto &audio = m_world->GetComponent<c_AudioSource>(entity);

    if (audio._alSource != 0) {
        alSourceStop(audio._alSource);
        alDeleteSources(1, &audio._alSource);
    }
}

void AudioSystem::Shutdown() {
    m_onSourceDestroyed.release();

    GetEventBus().Unsubscribe(Events::PlayModeStarted, m_onPlayID);
    GetEventBus().Unsubscribe(Events::PlayModeStopped, m_onStopID);

    for (auto &src: m_oneShotSources)
        alDeleteSources(1, &src);
    m_oneShotSources.clear();

    m_world->Each<c_AudioSource>([](entt::entity, c_AudioSource &audio) {
        if (audio._alSource != 0) {
            alSourceStop(audio._alSource);
            alDeleteSources(1, &audio._alSource);
            audio._alSource = 0;
        }
    });

    for (auto &buf: m_bufferCache | std::views::values)
        alDeleteBuffers(1, &buf);
    m_bufferCache.clear();

    alcMakeContextCurrent(nullptr);
    alcDestroyContext(m_context);
    alcCloseDevice(m_device);
}

ALuint AudioSystem::LoadBuffer(const std::string &path) {
    if (const auto it = m_bufferCache.find(path); it != m_bufferCache.end()) return it->second;

    const ALuint buf = LoadSoundFromDisk(path);
    m_bufferCache[path] = buf;
    return buf;
}

void AudioSystem::PlayOneShot(const std::string &path, float volume, float pitch) {
    if (path.empty()) return;

    const ALuint buffer = LoadBuffer(path);
    ALuint source = 0;
    alGenSources(1, &source);
    alSourcei(source, AL_BUFFER, static_cast<ALint>(buffer));
    alSourcef(source, AL_GAIN, volume);
    alSourcef(source, AL_PITCH, pitch);
    alSourcei(source, AL_LOOPING, AL_FALSE);
    alSourcei(source, AL_SOURCE_RELATIVE, AL_TRUE);
    alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
    alSourcePlay(source);

    m_oneShotSources.push_back(source);
}

void AudioSystem::SyncListeners(ECSWorld *ecs) {
    bool listenerFound = false;
    ecs->Each<c_Transform, c_CameraOrientation, c_Camera>(
        [&](entt::entity, const c_Transform &t, c_CameraOrientation &c, c_Camera &cam) {
            if (!listenerFound && cam.isMainCamera) {
                SetListenerTransform(t, c);
                listenerFound = true;
            }
    });

    if (!listenerFound) {
        constexpr c_Transform defaultTransform{};
        constexpr c_CameraOrientation defaultCameraOrientation{};
        SetListenerTransform(defaultTransform, defaultCameraOrientation);
    }
}

void AudioSystem::SyncSources(ECSWorld *ecs) {
    ecs->Each<c_AudioSource>([&](const entt::entity entity, c_AudioSource &audio) {
        if (audio.path.empty())
            return;

        if (audio._alSource == 0) {
            alGenSources(1, &audio._alSource);
            const ALuint buffer = LoadBuffer(audio.path);
            alSourcei(audio._alSource, AL_BUFFER, static_cast<ALint>(buffer));
        } else {
            ALint currentBuffer = 0;
            alGetSourcei(audio._alSource, AL_BUFFER, &currentBuffer);
            if (const ALuint expectedBuffer = LoadBuffer(audio.path); static_cast<ALuint>(currentBuffer) != expectedBuffer)
                alSourcei(audio._alSource, AL_BUFFER, static_cast<ALint>(expectedBuffer));
        }

        alSourcef(audio._alSource,  AL_GAIN, audio.volume);
        alSourcef(audio._alSource,  AL_PITCH, audio.pitch);
        alSourcei(audio._alSource,  AL_LOOPING, audio.loop ? AL_TRUE : AL_FALSE);
        alSource3f(audio._alSource, AL_VELOCITY, 0.0f, 0.0f, 0.0f);
        alSourcef(audio._alSource,  AL_REFERENCE_DISTANCE, audio.minDistance);
        alSourcef(audio._alSource,  AL_MAX_DISTANCE, audio.maxDistance);
        alSourcef(audio._alSource,  AL_ROLLOFF_FACTOR, audio.rolloff);

        if (audio.spatical && ecs->HasComponent<c_Transform>(entity)) {
            const glm::vec3 position = ecs->GetGlobalTransform(entity)[3];
            alSourcei(audio._alSource, AL_SOURCE_RELATIVE, AL_FALSE);
            alSource3f(audio._alSource, AL_POSITION, position.x, position.y, position.z);
        } else {
            alSourcei(audio._alSource, AL_SOURCE_RELATIVE, AL_TRUE);
            alSource3f(audio._alSource, AL_POSITION, 0.0f, 0.0f, 0.0f);
        }

        if (audio.request == AudioRequest::PLAY) {
            alSourcePlay(audio._alSource);
            audio.request = AudioRequest::NONE;
        }
        else if (audio.request == AudioRequest::STOP) {
            alSourceStop(audio._alSource);
            audio.request = AudioRequest::NONE;
        }
    });
}

void AudioSystem::CleanUpOneShot() {
    std::erase_if(
        m_oneShotSources,
        [&](const ALuint source) {
            ALint state = 0;
            alGetSourcei(source, AL_SOURCE_STATE, &state);
            if (state != AL_PLAYING) {
                alDeleteSources(1, &source);
                return true;
            }
            return false;
        });
}

ALuint LoadSoundFromDisk(const std::string &path) {
    // read file
    SF_INFO info = {};
    const auto fullPath = FilePath::RelativeToAbsolute(path);
    SNDFILE *file = sf_open(fullPath.c_str(), SFM_READ, &info);
    if (file == nullptr) {
        Logger::Log(LogLevel::ERROR, "AudioSystem: cannot open " + fullPath.string()
            + " " + sf_strerror(nullptr));
        return 0;
    }

    // choose sound format
    ALenum format;
    if (info.channels == 1)
        format = AL_FORMAT_MONO16;
    else if (info.channels == 2) {
        format = AL_FORMAT_STEREO16;
        Logger::Log(LogLevel::WARNING, "AudioSystem: " + path + " is stereo, it won't be 3D-positioned");
    }
    else {
        Logger::Log(LogLevel::ERROR, "AudioSystem: unsupported channels " + std::to_string(info.channels));
        sf_close(file);
        return 0;
    }

    // write sound in memory
    const int64_t arrSize = info.frames * (format == AL_FORMAT_MONO16 ? 1 : 2);
    std::vector<short> data(arrSize);
    const int64_t framesRead = sf_readf_short(file, data.data(), info.frames);

    sf_close(file);

    // pass data onto openal
    ALuint buffer;
    alGenBuffers(1, &buffer);
    alBufferData(buffer, format, data.data(), (ALsizei)(framesRead * info.channels * sizeof(short)), info.samplerate);

    return buffer;
}