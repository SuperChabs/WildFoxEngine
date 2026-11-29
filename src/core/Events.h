#pragma once

/// @file Events.h
/// @brief Names of all EventBus events, so a typo becomes a compile error

namespace Events {
    // notifications
    inline constexpr auto *PlayModeStarted = "play_mode_started"; ///< payload: std::string scene path
    inline constexpr auto *PlayModeStopped = "play_mode_stopped";
    inline constexpr auto *DebugPaused     = "debug_paused";
    inline constexpr auto *DebugResumed    = "debug_resumed";
    inline constexpr auto *TriggerEnter    = "trigger_enter"; ///< payload: std::pair<entt::entity, entt::entity>

    // requests
    inline constexpr auto *DebugPause  = "debug_pause";
    inline constexpr auto *DebugResume = "debug_resume";
}
