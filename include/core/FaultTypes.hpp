#pragma once

#include <cstdint>
#include <string>

namespace wms::core {

enum class FaultCode : std::uint8_t {
    None = 0,
    DoorOpen,
    WaterInletFailure,
    WaterDrainFailure,
    HeaterFailure,
    MotorFailure,
    Overflow,
    LeakDetected,
    OverTemperature,
    WatchdogTimeout,
    Unknown
};

inline const char* toString(FaultCode code) {
    switch (code) {
        case FaultCode::None: return "None";
        case FaultCode::DoorOpen: return "DoorOpen";
        case FaultCode::WaterInletFailure: return "WaterInletFailure";
        case FaultCode::WaterDrainFailure: return "WaterDrainFailure";
        case FaultCode::HeaterFailure: return "HeaterFailure";
        case FaultCode::MotorFailure: return "MotorFailure";
        case FaultCode::Overflow: return "Overflow";
        case FaultCode::LeakDetected: return "LeakDetected";
        case FaultCode::OverTemperature: return "OverTemperature";
        case FaultCode::WatchdogTimeout: return "WatchdogTimeout";
        default: return "Unknown";
    }
}

struct FaultRecord {
    FaultCode code{FaultCode::None};
    std::string description;
    bool active{false};
};

}  // namespace wms::core
