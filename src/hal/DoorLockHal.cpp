#include "hal/DoorLockHal.hpp"

#include "utils/Logger.hpp"

namespace wms::hal {

DoorLockHal::DoorLockHal(std::shared_ptr<drivers::IGpioDriver> gpio, std::uint8_t lockPin,
                         std::uint8_t doorSensePin)
    : gpio_(std::move(gpio)), lockPin_(lockPin), doorSensePin_(doorSensePin) {
    gpio_->configure(lockPin_, drivers::GpioMode::Output);
    gpio_->configure(doorSensePin_, drivers::GpioMode::Input);
    gpio_->write(doorSensePin_, drivers::GpioLevel::High);  // switch closed
}

HalResult DoorLockHal::lock() {
    if (gpio_->fault()) {
        return HalResult::fault("Door lock GPIO fault");
    }
    gpio_->write(lockPin_, drivers::GpioLevel::High);
    utils::Logger::instance().info("DoorLockHAL", "Door locked");
    return HalResult::ok();
}

HalResult DoorLockHal::unlock() {
    gpio_->write(lockPin_, drivers::GpioLevel::Low);
    utils::Logger::instance().info("DoorLockHAL", "Door unlocked");
    return HalResult::ok();
}

bool DoorLockHal::isLocked() const {
    drivers::GpioLevel lvl;
    gpio_->read(lockPin_, lvl);
    return lvl == drivers::GpioLevel::High;
}

bool DoorLockHal::doorClosed() const {
    drivers::GpioLevel lvl;
    gpio_->read(doorSensePin_, lvl);
    return lvl == drivers::GpioLevel::High;
}

bool DoorLockHal::fault() const {
    return gpio_->fault();
}

}  // namespace wms::hal
