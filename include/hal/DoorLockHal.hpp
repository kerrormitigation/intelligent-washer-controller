#pragma once

#include "drivers/IGpioDriver.hpp"
#include "hal/HalResult.hpp"

#include <memory>

namespace wms::hal {

/// Door interlock and lock solenoid HAL.
class DoorLockHal {
public:
    DoorLockHal(std::shared_ptr<drivers::IGpioDriver> gpio, std::uint8_t lockPin,
                std::uint8_t doorSensePin);

    HalResult lock();
    HalResult unlock();
    bool isLocked() const;
    bool doorClosed() const;
    bool fault() const;

private:
    std::shared_ptr<drivers::IGpioDriver> gpio_;
    std::uint8_t lockPin_;
    std::uint8_t doorSensePin_;
};

}  // namespace wms::hal
