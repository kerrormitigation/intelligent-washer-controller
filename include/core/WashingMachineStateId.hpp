#pragma once

#include <cstdint>

namespace wms::core {

/// Primary wash-cycle states (enum class per industrial spec).
enum class WashingMachineStateId : std::uint8_t {
    Idle = 0,
    FillWater,
    HeatWater,
    Wash,
    Rinse,
    Spin,
    Complete,
    Error
};

inline const char* toString(WashingMachineStateId id) {
    switch (id) {
        case WashingMachineStateId::Idle: return "IDLE";
        case WashingMachineStateId::FillWater: return "FILL_WATER";
        case WashingMachineStateId::HeatWater: return "HEAT_WATER";
        case WashingMachineStateId::Wash: return "WASH";
        case WashingMachineStateId::Rinse: return "RINSE";
        case WashingMachineStateId::Spin: return "SPIN";
        case WashingMachineStateId::Complete: return "COMPLETE";
        case WashingMachineStateId::Error: return "ERROR";
        default: return "UNKNOWN";
    }
}

}  // namespace wms::core
