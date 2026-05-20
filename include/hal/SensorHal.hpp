#pragma once

#include "drivers/IAdcDriver.hpp"
#include "hal/DoorLockHal.hpp"
#include "hal/HeaterHal.hpp"
#include "hal/HalResult.hpp"
#include "hal/PumpHal.hpp"

#include <memory>

namespace wms::hal {

struct SensorSnapshot {
    utils::WaterLevelLiters waterLevel{0};
    utils::TemperatureCelsius temperature{20};
    bool doorClosed{true};
    bool overflow{false};
    bool leakDetected{false};
};

/// Aggregated sensor HAL fusing ADC, pump, and door subsystems.
class SensorHal {
public:
    SensorHal(std::shared_ptr<drivers::IAdcDriver> adc,
              std::shared_ptr<PumpHal> pump, std::shared_ptr<HeaterHal> heater,
              std::shared_ptr<DoorLockHal> doorLock, std::uint8_t leakAdcChannel);

    SensorSnapshot read() const;
    bool safetyOk() const;
    HalResult selfTest();

private:
    std::shared_ptr<drivers::IAdcDriver> adc_;
    std::shared_ptr<PumpHal> pump_;
    std::shared_ptr<HeaterHal> heater_;
    std::shared_ptr<DoorLockHal> doorLock_;
    std::uint8_t leakChannel_;
};

}  // namespace wms::hal
