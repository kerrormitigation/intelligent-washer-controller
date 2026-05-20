#include "drivers/SimulatedWaterDriver.hpp"

#include <algorithm>

namespace wms::drivers {

SimulatedWaterDriver::SimulatedWaterDriver(float fillRateLps, float drainRateLps)
    : fillRateLps_(fillRateLps), drainRateLps_(drainRateLps) {}

void SimulatedWaterDriver::openInlet() {
    if (!inletFault_) {
        inletOpen_ = true;
    }
}

void SimulatedWaterDriver::closeInlet() {
    inletOpen_ = false;
}

void SimulatedWaterDriver::openDrain() {
    if (!drainFault_) {
        drainOpen_ = true;
    }
}

void SimulatedWaterDriver::closeDrain() {
    drainOpen_ = false;
}

utils::WaterLevelLiters SimulatedWaterDriver::level() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return level_;
}

void SimulatedWaterDriver::simulateTick(utils::Milliseconds deltaMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    const float deltaSec = static_cast<float>(deltaMs) / 1000.0f;

    if (inletOpen_ && !inletFault_) {
        level_ = std::min(kMaxLevel, level_ + fillRateLps_ * deltaSec);
    }
    if (drainOpen_ && !drainFault_) {
        level_ = std::max(0.0f, level_ - drainRateLps_ * deltaSec);
    }
}

bool SimulatedWaterDriver::inletFault() const {
    return inletFault_;
}

bool SimulatedWaterDriver::drainFault() const {
    return drainFault_;
}

void SimulatedWaterDriver::setLevel(utils::WaterLevelLiters level) {
    std::lock_guard<std::mutex> lock(mutex_);
    level_ = std::clamp(level, 0.0f, kMaxLevel);
}

void SimulatedWaterDriver::injectInletFault(bool fault) {
    inletFault_ = fault;
    if (fault) {
        inletOpen_ = false;
    }
}

void SimulatedWaterDriver::injectDrainFault(bool fault) {
    drainFault_ = fault;
    if (fault) {
        drainOpen_ = false;
    }
}

}  // namespace wms::drivers
