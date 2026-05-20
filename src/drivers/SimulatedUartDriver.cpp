#include "drivers/SimulatedUartDriver.hpp"

#include "utils/Logger.hpp"

namespace wms::drivers {

DriverError SimulatedUartDriver::open(std::uint32_t baudRate) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (fault_) {
        return DriverError::HardwareFault;
    }
    baud_ = baudRate;
    open_ = true;
    wms::utils::Logger::instance().info("UartDriver", "Opened at", baudRate, "baud");
    return DriverError::Ok;
}

void SimulatedUartDriver::close() {
    std::lock_guard<std::mutex> lock(mutex_);
    open_ = false;
}

DriverError SimulatedUartDriver::write(const std::vector<std::uint8_t>& data) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!open_ || fault_) {
        return DriverError::Busy;
    }
    for (auto b : data) {
        rxBuffer_.push_back(b);  // loopback simulation
    }
    return DriverError::Ok;
}

DriverError SimulatedUartDriver::read(std::vector<std::uint8_t>& data, std::size_t maxBytes) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!open_ || fault_) {
        return DriverError::Busy;
    }
    data.clear();
    while (!rxBuffer_.empty() && data.size() < maxBytes) {
        data.push_back(rxBuffer_.front());
        rxBuffer_.pop_front();
    }
    return DriverError::Ok;
}

bool SimulatedUartDriver::fault() const {
    return fault_;
}

}  // namespace wms::drivers
