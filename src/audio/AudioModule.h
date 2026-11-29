/**
 * @file AudioModule.h
 * @brief 
 *
 * @author SuperChabs
 * @date 28.11.26
 */

#pragma once
#include "core/IModule.h"
#include "ECS/World.h"
#include "ECS/systems/AudioSystem.h"

/**
 * @brief audio module lmao
 */
class AudioModule : public IModule {
    std::unique_ptr<AudioSystem> m_audioSystem;

    ECSWorld &m_world;

public:
    explicit AudioModule(ECSWorld *world);

    bool OnInitialize() override;
    void Update(float deltaTime) override;
    void Shutdown() override;

    [[nodiscard]] const char *GetName() const override { return "AudioModule"; }
    [[nodiscard]] bool IsRequired() const override { return false; }

    [[nodiscard]] AudioSystem *GetAudioSystem() const { return m_audioSystem.get(); }
};