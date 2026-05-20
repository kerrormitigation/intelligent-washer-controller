#pragma once

#include "utils/Types.hpp"

namespace wms::drivers {

/// Simulated heating element driver.
class IHeaterDriver {
public:
    virtual ~IHeaterDriver() = default;

    virtual void enable() = 0;
    virtual void disable() = 0;
    virtual utils::TemperatureCelsius temperature() const = 0;
    virtual void simulateTick(utils::Milliseconds deltaMs) = 0;
    virtual bool hasFault() const = 0;
};

}  // namespace wms::drivers
