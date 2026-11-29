#pragma once

#include <AL/al.h>
#include <string>

enum class AudioRequest {
    NONE,
    PLAY,
    STOP
};

struct c_AudioSource {
    std::string path;
    float volume     = 1.0f;
    float pitch      = 1.0f;
    bool loop        = false;
    bool spatical    = true;
    bool playOnStart = false;

    float minDistance = 1.0f;
    float maxDistance = 50.0f;
    float rolloff     = 1.0f;

    ALuint _alSource = 0;
    AudioRequest request = AudioRequest::NONE;
};