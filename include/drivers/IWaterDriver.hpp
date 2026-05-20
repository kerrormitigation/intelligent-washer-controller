#pragma once

#include "utils/Types.hpp"

namespace wms::drivers {

/// Simulated water inlet/outlet valve driver.
class IWaterDriver {
public:
    virtual ~IWaterDriver() = default;

    virtual void openInlet() = 0;
    virtual void closeInlet() = 0;
    virtual void openDrain() = 0;
    virtual void closeDrain() = 0;
    virtual utils::WaterLevelLiters level() const = 0;
    virtual void simulateTick(utils::Milliseconds deltaMs) = 0;
    virtual bool inletFault() const = 0;
    virtual bool drainFault() const = 0;
};

}  // namespace wms::drivers
