#pragma once

#include "hal/DoorLockHal.hpp"
#include "hal/HeaterHal.hpp"
#include "hal/MotorHal.hpp"
#include "hal/PumpHal.hpp"
#include "hal/SensorHal.hpp"

#include "drivers/SimulatedAdcDriver.hpp"
#include "drivers/SimulatedGpioDriver.hpp"
#include "drivers/SimulatedI2cDriver.hpp"
#include "drivers/SimulatedPwmDriver.hpp"
#include "drivers/SimulatedUartDriver.hpp"

#include <memory>

namespace wms::hal {

struct EmbeddedDrivers {
    std::shared_ptr<drivers::SimulatedGpioDriver> gpio;
    std::shared_ptr<drivers::SimulatedPwmDriver> pwm;
    std::shared_ptr<drivers::SimulatedUartDriver> uart;
    std::shared_ptr<drivers::SimulatedI2cDriver> i2c;
    std::shared_ptr<drivers::SimulatedAdcDriver> adc;
};

struct HalBundle {
    EmbeddedDrivers drivers;
    std::shared_ptr<MotorHal> motor;
    std::shared_ptr<PumpHal> pump;
    std::shared_ptr<HeaterHal> heater;
    std::shared_ptr<SensorHal> sensor;
    std::shared_ptr<DoorLockHal> doorLock;
};

class HalFactory {
public:
    static HalBundle createSimulated();
    static void tickAll(HalBundle& bundle, utils::Milliseconds deltaMs);
};

}  // namespace wms::hal
