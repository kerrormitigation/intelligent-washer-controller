#include "drivers/SimulatedAdcDriver.hpp"

namespace wms::drivers {

DriverError SimulatedAdcDriver::readChannel(std::uint8_t channel, std::uint16_t& raw) const {
    if (channel >= kChannels || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    raw = values_[channel];
    return DriverError::Ok;
}

float SimulatedAdcDriver::toVoltage(std::uint16_t raw) const {
    return (static_cast<float>(raw) / static_cast<float>(kMaxRaw)) * 3.3f;
}

bool SimulatedAdcDriver::fault() const {
    return fault_;
}

void SimulatedAdcDriver::setChannelValue(std::uint8_t channel, std::uint16_t raw) {
    if (channel >= kChannels) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    values_[channel] = std::min(raw, kMaxRaw);
}

void SimulatedAdcDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
}

}  // namespace wms::drivers
