/**
 * @file AudioModule.cpp
 * @brief 
 *
 * @author SuperChabs
 * @date 28.11.26
 */

#include "AudioModule.h"

#include "core/logging/Logger.h"

AudioModule::AudioModule(ECSWorld *world) : m_world(*world) {
}

bool AudioModule::OnInitialize() {
    try {
        m_audioSystem = std::make_unique<AudioSystem>();

        if ( m_audioSystem->Init(&m_world)) {
            Logger::Log(LogLevel::INFO, "Successfully initialized Audio module");
            return true;
        }

        return false;
    } catch (std::exception &e) {
        Logger::Log(LogLevel::ERROR, "Exception creating audio module: " + std::string(e.what()));

        return false;
    }
}

void AudioModule::Update(float deltaTime) {
    m_audioSystem->Update();
}

void AudioModule::Shutdown() {
    m_audioSystem->Shutdown();
    m_audioSystem.reset();
}
