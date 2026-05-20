#pragma once

#include "utils/Types.hpp"

namespace wms::drivers {

/// Low-level motor driver interface (simulated embedded hardware).
class IMotorDriver {
public:
    virtual ~IMotorDriver() = default;

    virtual void enable() = 0;
    virtual void disable() = 0;
    virtual void setSpeedRpm(utils::Rpm rpm) = 0;
    virtual utils::Rpm currentSpeedRpm() const = 0;
    virtual bool isRunning() const = 0;
    virtual bool hasFault() const = 0;
};

}  // namespace wms::drivers
