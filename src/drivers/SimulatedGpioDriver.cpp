#include "drivers/SimulatedGpioDriver.hpp"

#include "utils/Logger.hpp"

namespace wms::drivers {

DriverError SimulatedGpioDriver::configure(std::uint8_t pin, GpioMode mode) {
    if (pin >= kPinCount || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    modes_[pin] = mode;
    wms::utils::Logger::instance().debug("GpioDriver", "Pin", static_cast<int>(pin),
                                         mode == GpioMode::Output ? "OUTPUT" : "INPUT");
    return DriverError::Ok;
}

DriverError SimulatedGpioDriver::write(std::uint8_t pin, GpioLevel level) {
    if (pin >= kPinCount || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    if (modes_[pin] != GpioMode::Output) {
        return DriverError::InvalidParam;
    }
    levels_[pin] = level;
    return DriverError::Ok;
}

DriverError SimulatedGpioDriver::read(std::uint8_t pin, GpioLevel& level) const {
    if (pin >= kPinCount || fault_) {
        return DriverError::InvalidParam;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    level = levels_[pin];
    return DriverError::Ok;
}

bool SimulatedGpioDriver::fault() const {
    return fault_;
}

void SimulatedGpioDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
}

}  // namespace wms::drivers
