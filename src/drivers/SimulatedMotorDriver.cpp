#include "drivers/SimulatedMotorDriver.hpp"

#include <algorithm>

namespace wms::drivers {

void SimulatedMotorDriver::enable() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!fault_) {
        enabled_ = true;
    }
}

void SimulatedMotorDriver::disable() {
    std::lock_guard<std::mutex> lock(mutex_);
    enabled_ = false;
    targetRpm_ = 0;
}

void SimulatedMotorDriver::setSpeedRpm(utils::Rpm rpm) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!fault_) {
        targetRpm_ = rpm;
    }
}

utils::Rpm SimulatedMotorDriver::currentSpeedRpm() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return currentRpm_;
}

bool SimulatedMotorDriver::isRunning() const {
    return enabled_ && currentRpm_ > 0;
}

bool SimulatedMotorDriver::hasFault() const {
    return fault_;
}

void SimulatedMotorDriver::simulateTick(utils::Milliseconds deltaMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (fault_ || !enabled_) {
        currentRpm_ = 0;
        return;
    }

    const float deltaSec = static_cast<float>(deltaMs) / 1000.0f;
    const int ramp = static_cast<int>(300.0f * deltaSec);  // RPM per second ramp

    if (currentRpm_ < targetRpm_) {
        currentRpm_ = std::min(targetRpm_, currentRpm_ + static_cast<utils::Rpm>(ramp));
    } else if (currentRpm_ > targetRpm_) {
        currentRpm_ = (currentRpm_ > static_cast<utils::Rpm>(ramp))
                          ? currentRpm_ - static_cast<utils::Rpm>(ramp)
                          : 0;
    }
}

void SimulatedMotorDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
    if (fault_) {
        enabled_ = false;
        currentRpm_ = 0;
        targetRpm_ = 0;
    }
}

}  // namespace wms::drivers
