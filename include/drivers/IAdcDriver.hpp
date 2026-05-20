#pragma once

#include "drivers/DriverTypes.hpp"

namespace wms::drivers {

/// Simulated SAR ADC for level/temperature sensing.
class IAdcDriver {
public:
    virtual ~IAdcDriver() = default;

    virtual DriverError readChannel(std::uint8_t channel, std::uint16_t& raw) const = 0;
    virtual float toVoltage(std::uint16_t raw) const = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::drivers
