#pragma once

#include "utils/Types.hpp"

namespace wms::hal {

/// Hardware abstraction for water management.
class IWaterHal {
public:
    virtual ~IWaterHal() = default;

    virtual void startFill() = 0;
    virtual void stopFill() = 0;
    virtual void startDrain() = 0;
    virtual void stopDrain() = 0;
    virtual utils::WaterLevelLiters level() const = 0;
    virtual bool fault() const = 0;
};

} 