#pragma once

#include <cstdint>
#include <string>

namespace wms::drivers {

enum class DriverError : std::uint8_t {
    Ok = 0,
    Busy,
    Timeout,
    Nack,
    InvalidParam,
    HardwareFault
};

inline const char* toString(DriverError e) {
    switch (e) {
        case DriverError::Ok: return "Ok";
        case DriverError::Busy: return "Busy";
        case DriverError::Timeout: return "Timeout";
        case DriverError::Nack: return "Nack";
        case DriverError::InvalidParam: return "InvalidParam";
        case DriverError::HardwareFault: return "HardwareFault";
        default: return "Unknown";
    }
}

enum class GpioMode : std::uint8_t { Input, Output };
enum class GpioLevel : std::uint8_t { Low = 0, High = 1 };

}  // namespace wms::drivers
