#include "hal/PumpHal.hpp"

#include <algorithm>

#include "drivers/SimulatedAdcDriver.hpp"
#include "utils/Logger.hpp"

namespace wms::hal {

namespace {
constexpr float kFillRateLps = 0.05f;
constexpr float kDrainRateLps = 0.08f;
constexpr float kMaxLevel = 50.0f;
}  // namespace

PumpHal::PumpHal(std::shared_ptr<drivers::IGpioDriver> gpio,
                 std::shared_ptr<drivers::IAdcDriver> adc, std::uint8_t inletPin,
                 std::uint8_t drainPin, std::uint8_t levelAdcChannel)
    : gpio_(std::move(gpio)),
      adc_(std::move(adc)),
      inletPin_(inletPin),
      drainPin_(drainPin),
      levelChannel_(levelAdcChannel) {}

HalResult PumpHal::startFill() {
    if (gpio_->fault() || adc_->fault()) {
        return HalResult::fault("Pump GPIO/ADC fault");
    }
    gpio_->write(drainPin_, drivers::GpioLevel::Low);
    gpio_->write(inletPin_, drivers::GpioLevel::High);
    filling_ = true;
    draining_ = false;
    utils::Logger::instance().info("PumpHAL", "Fill started");
    return HalResult::ok();
}

HalResult PumpHal::stopFill() {
    gpio_->write(inletPin_, drivers::GpioLevel::Low);
    filling_ = false;
    return HalResult::ok();
}

HalResult PumpHal::startDrain() {
    if (gpio_->fault()) {
        return HalResult::fault("Pump GPIO fault");
    }
    gpio_->write(inletPin_, drivers::GpioLevel::Low);
    gpio_->write(drainPin_, drivers::GpioLevel::High);
    draining_ = true;
    filling_ = false;
    utils::Logger::instance().info("PumpHAL", "Drain started");
    return HalResult::ok();
}

HalResult PumpHal::stopDrain() {
    gpio_->write(drainPin_, drivers::GpioLevel::Low);
    draining_ = false;
    return HalResult::ok();
}

utils::WaterLevelLiters PumpHal::level() const {
    return simulatedLevel_;
}

bool PumpHal::fault() const {
    return gpio_->fault() || adc_->fault();
}

void PumpHal::simulateTick(utils::Milliseconds deltaMs) {
    const float dt = static_cast<float>(deltaMs) / 1000.0f;
    if (filling_) {
        simulatedLevel_ = std::min(kMaxLevel, simulatedLevel_ + kFillRateLps * dt);
    }
    if (draining_) {
        simulatedLevel_ = std::max(0.0f, simulatedLevel_ - kDrainRateLps * dt);
    }
    if (auto* adc = dynamic_cast<drivers::SimulatedAdcDriver*>(adc_.get())) {
        const auto raw = static_cast<std::uint16_t>((simulatedLevel_ / kMaxLevel) * 4095);
        adc->setChannelValue(levelChannel_, raw);
    }
}

}  // namespace wms::hal
