#pragma once

#include "drivers/ISensorDriver.hpp"

#include "drivers/IHeaterDriver.hpp"
#include "drivers/IWaterDriver.hpp"

#include <memory>
#include <mutex>

namespace wms::drivers {

/// Sensor fusion layer reading from water/heater subsystems.
class SimulatedSensorDriver : public ISensorDriver {
public:
    SimulatedSensorDriver(std::shared_ptr<IWaterDriver> water,
                          std::shared_ptr<IHeaterDriver> heater);

    SensorReadings read() const override;
    void setDoorClosed(bool closed) override;
    void injectFault(bool overflow, bool leak) override;

private:
    std::shared_ptr<IWaterDriver> water_;
    std::shared_ptr<IHeaterDriver> heater_;
    mutable std::mutex mutex_;
    bool doorClosed_{true};
    bool overflow_{false};
    bool leak_{false};
};

}  // namespace wms::drivers
