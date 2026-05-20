#include "drivers/SimulatedHeaterDriver.hpp"

namespace wms::drivers {

void SimulatedHeaterDriver::enable() {
    if (!fault_) {
        enabled_ = true;
    }
}

void SimulatedHeaterDriver::disable() {
    enabled_ = false;
}

utils::TemperatureCelsius SimulatedHeaterDriver::temperature() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return temp_;
}

void SimulatedHeaterDriver::simulateTick(utils::Milliseconds deltaMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    const float deltaSec = static_cast<float>(deltaMs) / 1000.0f;

    if (fault_) {
        return;
    }

    if (enabled_) {
        temp_ += 2.5f * deltaSec;  // heating rate °C/s
    } else if (temp_ > ambient_) {
        temp_ -= 0.3f * deltaSec;  // cooling rate °C/s
    }

    if (temp_ > 95.0f) {
        fault_ = true;
        enabled_ = false;
    }
}

bool SimulatedHeaterDriver::hasFault() const {
    return fault_;
}

void SimulatedHeaterDriver::setAmbient(utils::TemperatureCelsius ambient) {
    std::lock_guard<std::mutex> lock(mutex_);
    ambient_ = ambient;
}

void SimulatedHeaterDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
    enabled_ = false;
}

}  // namespace wms::drivers
