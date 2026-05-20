#pragma once

#include "drivers/IGpioDriver.hpp"
#include "drivers/II2cDriver.hpp"
#include "hal/HalResult.hpp"
#include "utils/Types.hpp"

#include <memory>

namespace wms::hal {

/// Water heater HAL: relay GPIO + temperature via I2C sensor IC.
class HeaterHal {
public:
    static constexpr std::uint8_t kTempSensorAddr = 0x48;

    HeaterHal(std::shared_ptr<drivers::IGpioDriver> gpio,
              std::shared_ptr<drivers::II2cDriver> i2c, std::uint8_t relayPin);

    HalResult heatOn();
    HalResult heatOff();
    utils::TemperatureCelsius temperature() const;
    bool fault() const;

    void tick(utils::Milliseconds deltaMs);

private:
    std::shared_ptr<drivers::IGpioDriver> gpio_;
    std::shared_ptr<drivers::II2cDriver> i2c_;
    std::uint8_t relayPin_;
    utils::TemperatureCelsius temp_{20.0f};
    bool heating_{false};
};

}  // namespace wms::hal
