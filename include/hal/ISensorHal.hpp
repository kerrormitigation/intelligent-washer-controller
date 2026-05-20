#pragma once

#include "drivers/ISensorDriver.hpp"

namespace wms::hal {

/// Hardware abstraction for sensor subsystem.
class ISensorHal {
public:
    virtual ~ISensorHal() = default;

    virtual drivers::SensorReadings read() const = 0;
    virtual bool doorClosed() const = 0;
    virtual bool safetyOk() const = 0;
};

}  // namespace wms::hal
