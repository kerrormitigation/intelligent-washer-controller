#include "drivers/SimulatedPwmDriver.hpp"

#include <algorithm>

#include "utils/Logger.hpp"

namespace wms::drivers {

DriverError SimulatedPwmDriver::start(std::uint8_t channel, utils::Rpm frequencyHz,
                                      float dutyPercent) {
    if (channel >= kChannels || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    duty_[channel] = std::clamp(dutyPercent, 0.0f, 100.0f);
    active_[channel] = true;
    wms::utils::Logger::instance().debug("PwmDriver", "CH", static_cast<int>(channel),
                                         "freq", frequencyHz, "duty", duty_[channel]);
    return DriverError::Ok;
}

DriverError SimulatedPwmDriver::stop(std::uint8_t channel) {
    if (channel >= kChannels) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    active_[channel] = false;
    duty_[channel] = 0.0f;
    return DriverError::Ok;
}

DriverError SimulatedPwmDriver::setDuty(std::uint8_t channel, float dutyPercent) {
    if (channel >= kChannels || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    duty_[channel] = std::clamp(dutyPercent, 0.0f, 100.0f);
    return DriverError::Ok;
}

float SimulatedPwmDriver::currentDuty(std::uint8_t channel) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return channel < kChannels ? duty_[channel] : 0.0f;
}

bool SimulatedPwmDriver::fault() const {
    return fault_;
}

void SimulatedPwmDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
}

}  // namespace wms::drivers
