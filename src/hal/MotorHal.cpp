#include "hal/MotorHal.hpp"

#include <algorithm>

#include "utils/Logger.hpp"

namespace wms::hal {

MotorHal::MotorHal(std::shared_ptr<drivers::IGpioDriver> gpio,
                   std::shared_ptr<drivers::IPwmDriver> pwm, std::uint8_t enablePin,
                   std::uint8_t pwmChannel)
    : gpio_(std::move(gpio)), pwm_(std::move(pwm)), enablePin_(enablePin), pwmChannel_(pwmChannel) {
    gpio_->configure(enablePin_, drivers::GpioMode::Output);
}

HalResult MotorHal::start(utils::Rpm rpm) {
    if (gpio_->fault() || pwm_->fault()) {
        return HalResult::fault("Motor HAL hardware fault");
    }
    targetRpm_ = rpm;
    const float duty = std::min(100.0f, static_cast<float>(rpm) / 12.0f);
    gpio_->write(enablePin_, drivers::GpioLevel::High);
    pwm_->start(pwmChannel_, 20000, duty);
    utils::Logger::instance().info("MotorHAL", "Motor start RPM", rpm);
    return HalResult::ok();
}

HalResult MotorHal::stop() {
    targetRpm_ = 0;
    pwm_->stop(pwmChannel_);
    gpio_->write(enablePin_, drivers::GpioLevel::Low);
    currentRpm_ = 0;
    return HalResult::ok();
}

utils::Rpm MotorHal::speed() const {
    return currentRpm_;
}

bool MotorHal::fault() const {
    return gpio_->fault() || pwm_->fault();
}

void MotorHal::tick(utils::Milliseconds deltaMs) {
    const int ramp = static_cast<int>(300.0f * (static_cast<float>(deltaMs) / 1000.0f));
    if (currentRpm_ < targetRpm_) {
        currentRpm_ = std::min(targetRpm_, currentRpm_ + static_cast<utils::Rpm>(ramp));
    } else if (currentRpm_ > targetRpm_) {
        currentRpm_ = (currentRpm_ > static_cast<utils::Rpm>(ramp))
                          ? currentRpm_ - static_cast<utils::Rpm>(ramp)
                          : 0;
    }
}

}  // namespace wms::hal
