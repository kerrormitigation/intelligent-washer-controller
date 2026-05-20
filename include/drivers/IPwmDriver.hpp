#pragma once

#include "drivers/DriverTypes.hpp"

#include "utils/Types.hpp"

namespace wms::drivers {

/// Simulated PWM timer channel for motor/heater control.
class IPwmDriver {
public:
    virtual ~IPwmDriver() = default;

    virtual DriverError start(std::uint8_t channel, utils::Rpm frequencyHz,
                              float dutyPercent) = 0;
    virtual DriverError stop(std::uint8_t channel) = 0;
    virtual DriverError setDuty(std::uint8_t channel, float dutyPercent) = 0;
    virtual float currentDuty(std::uint8_t channel) const = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::drivers
