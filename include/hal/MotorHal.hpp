#pragma once

#include "drivers/IGpioDriver.hpp"
#include "drivers/IPwmDriver.hpp"
#include "hal/HalResult.hpp"
#include "utils/Types.hpp"

#include <memory>

namespace wms::hal {

/// Drum motor HAL: enable via GPIO, speed via PWM.
class MotorHal {
public:
    MotorHal(std::shared_ptr<drivers::IGpioDriver> gpio,
             std::shared_ptr<drivers::IPwmDriver> pwm, std::uint8_t enablePin,
             std::uint8_t pwmChannel);

    HalResult start(utils::Rpm rpm);
    HalResult stop();
    utils::Rpm speed() const;
    bool fault() const;

    void tick(utils::Milliseconds deltaMs);

private:
    std::shared_ptr<drivers::IGpioDriver> gpio_;
    std::shared_ptr<drivers::IPwmDriver> pwm_;
    std::uint8_t enablePin_;
    std::uint8_t pwmChannel_;
    utils::Rpm targetRpm_{0};
    utils::Rpm currentRpm_{0};
};

}  // namespace wms::hal
