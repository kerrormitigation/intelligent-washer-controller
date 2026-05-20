#include "hal/HeaterHal.hpp"

#include "utils/Logger.hpp"

namespace wms::hal {

HeaterHal::HeaterHal(std::shared_ptr<drivers::IGpioDriver> gpio,
                     std::shared_ptr<drivers::II2cDriver> i2c, std::uint8_t relayPin)
    : gpio_(std::move(gpio)), i2c_(std::move(i2c)), relayPin_(relayPin) {
    gpio_->configure(relayPin_, drivers::GpioMode::Output);
    if (auto* bus = dynamic_cast<drivers::SimulatedI2cDriver*>(i2c_.get())) {
        bus->registerDevice(kTempSensorAddr, std::vector<std::uint8_t>(16, 0));
    }
}

HalResult HeaterHal::heatOn() {
    if (gpio_->fault() || i2c_->fault()) {
        return HalResult::fault("Heater HAL fault");
    }
    gpio_->write(relayPin_, drivers::GpioLevel::High);
    heating_ = true;
    utils::Logger::instance().info("HeaterHAL", "Heater ON");
    return HalResult::ok();
}

HalResult HeaterHal::heatOff() {
    gpio_->write(relayPin_, drivers::GpioLevel::Low);
    heating_ = false;
    return HalResult::ok();
}

utils::TemperatureCelsius HeaterHal::temperature() const {
    return temp_;
}

bool HeaterHal::fault() const {
    return gpio_->fault() || i2c_->fault() || temp_ > 95.0f;
}

void HeaterHal::tick(utils::Milliseconds deltaMs) {
    const float dt = static_cast<float>(deltaMs) / 1000.0f;
    if (heating_) {
        temp_ += 2.5f * dt;
    } else if (temp_ > 20.0f) {
        temp_ -= 0.3f * dt;
    }

    if (auto* bus = dynamic_cast<drivers::SimulatedI2cDriver*>(i2c_.get())) {
        const int raw = static_cast<int>(temp_ * 100.0f);
        bus->registerDevice(kTempSensorAddr,
                            {0, static_cast<std::uint8_t>((raw >> 8) & 0xFF),
                             static_cast<std::uint8_t>(raw & 0xFF)});
    }
}

}  // namespace wms::hal
