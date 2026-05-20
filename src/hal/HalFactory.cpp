#include "hal/HalFactory.hpp"

#include "utils/Logger.hpp"

namespace wms::hal {

namespace {
// Board pin map
constexpr std::uint8_t kMotorEnable = 0;
constexpr std::uint8_t kPumpInlet = 1;
constexpr std::uint8_t kPumpDrain = 2;
constexpr std::uint8_t kHeaterRelay = 3;
constexpr std::uint8_t kDoorLock = 4;
constexpr std::uint8_t kDoorSense = 5;
constexpr std::uint8_t kMotorPwmCh = 0;
constexpr std::uint8_t kAdcWaterLevel = 0;
constexpr std::uint8_t kAdcLeak = 1;
}  // namespace

HalBundle HalFactory::createSimulated() {
    HalBundle bundle;
    bundle.drivers.gpio = std::make_shared<drivers::SimulatedGpioDriver>();
    bundle.drivers.pwm = std::make_shared<drivers::SimulatedPwmDriver>();
    bundle.drivers.uart = std::make_shared<drivers::SimulatedUartDriver>();
    bundle.drivers.i2c = std::make_shared<drivers::SimulatedI2cDriver>();
    bundle.drivers.adc = std::make_shared<drivers::SimulatedAdcDriver>();

    bundle.drivers.uart->open(115200);

    for (std::uint8_t p = 0; p < 6; ++p) {
        bundle.drivers.gpio->configure(
            p, p == kDoorSense ? drivers::GpioMode::Input : drivers::GpioMode::Output);
    }
    bundle.drivers.gpio->write(kDoorSense, drivers::GpioLevel::High);

    bundle.pump = std::make_shared<PumpHal>(bundle.drivers.gpio, bundle.drivers.adc, kPumpInlet,
                                            kPumpDrain, kAdcWaterLevel);
    bundle.heater =
        std::make_shared<HeaterHal>(bundle.drivers.gpio, bundle.drivers.i2c, kHeaterRelay);
    bundle.doorLock =
        std::make_shared<DoorLockHal>(bundle.drivers.gpio, kDoorLock, kDoorSense);
    bundle.motor = std::make_shared<MotorHal>(bundle.drivers.gpio, bundle.drivers.pwm,
                                              kMotorEnable, kMotorPwmCh);
    bundle.sensor = std::make_shared<SensorHal>(bundle.drivers.adc, bundle.pump, bundle.heater,
                                                 bundle.doorLock, kAdcLeak);

    utils::Logger::instance().info("HalFactory", "Simulated HAL stack initialized");
    return bundle;
}

void HalFactory::tickAll(HalBundle& bundle, utils::Milliseconds deltaMs) {
    bundle.pump->simulateTick(deltaMs);
    bundle.heater->tick(deltaMs);
    bundle.motor->tick(deltaMs);
}

}  // namespace wms::hal
