#pragma once

#include <cstdint>
#include <string>

namespace wms::utils {

/// System-wide type aliases for embedded-style consistency.
using Milliseconds = std::uint64_t;
using TemperatureCelsius = float;
using WaterLevelLiters = float;
using Rpm = std::uint32_t;

/// Washing cycle identifiers.
enum class CycleType : std::uint8_t {
    Quick = 0,
    Normal,
    Heavy,
    Delicate
};

/// Operational events propagated through the event manager.
enum class SystemEvent : std::uint8_t {
    StartRequested,
    PauseRequested,
    ResumeRequested,
    StopRequested,
    DoorOpened,
    DoorClosed,
    WaterLevelReached,
    TemperatureReached,
    WashComplete,
    SpinComplete,
    FaultDetected,
    FaultCleared,
    WatchdogTimeout,
    Tick
};

inline const char* toString(SystemEvent event) {
    switch (event) {
        case SystemEvent::StartRequested: return "StartRequested";
        case SystemEvent::PauseRequested: return "PauseRequested";
        case SystemEvent::ResumeRequested: return "ResumeRequested";
        case SystemEvent::StopRequested: return "StopRequested";
        case SystemEvent::DoorOpened: return "DoorOpened";
        case SystemEvent::DoorClosed: return "DoorClosed";
        case SystemEvent::WaterLevelReached: return "WaterLevelReached";
        case SystemEvent::TemperatureReached: return "TemperatureReached";
        case SystemEvent::WashComplete: return "WashComplete";
        case SystemEvent::SpinComplete: return "SpinComplete";
        case SystemEvent::FaultDetected: return "FaultDetected";
        case SystemEvent::FaultCleared: return "FaultCleared";
        case SystemEvent::WatchdogTimeout: return "WatchdogTimeout";
        case SystemEvent::Tick: return "Tick";
        default: return "Unknown";
    }
}

}  // namespace wms::utils
