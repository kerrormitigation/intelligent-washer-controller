#pragma once

#include "utils/Types.hpp"

namespace wms::drivers {

struct SensorReadings {
    utils::WaterLevelLiters waterLevel{0.0f};
    utils::TemperatureCelsius temperature{20.0f};
    bool doorClosed{true};
    bool drumLocked{false};
    bool overflow{false};
    bool leakDetected{false};
};

/// Aggregated sensor driver for drum, door, and safety sensors.
class ISensorDriver {
public:
    virtual ~ISensorDriver() = default;

    virtual SensorReadings read() const = 0;
    virtual void setDoorClosed(bool closed) = 0;
    virtual void injectFault(bool overflow, bool leak) = 0;
};

}  // namespace wms::drivers
