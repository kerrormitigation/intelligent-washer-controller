#pragma once

#include "drivers/DriverTypes.hpp"

namespace wms::drivers {

/// Simulated GPIO peripheral (MCU pin bank).
class IGpioDriver {
public:
    virtual ~IGpioDriver() = default;

    virtual DriverError configure(std::uint8_t pin, GpioMode mode) = 0;
    virtual DriverError write(std::uint8_t pin, GpioLevel level) = 0;
    virtual DriverError read(std::uint8_t pin, GpioLevel& level) const = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::drivers
