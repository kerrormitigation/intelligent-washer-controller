#pragma once

#include "utils/Types.hpp"

namespace wms::hal {

/// Hardware abstraction for drum motor control.
class IMotorHal {
public:
    virtual ~IMotorHal() = default;

    virtual void start(utils::Rpm rpm) = 0;
    virtual void stop() = 0;
    virtual utils::Rpm speed() const = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::hal
