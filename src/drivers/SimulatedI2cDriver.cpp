#include "drivers/SimulatedI2cDriver.hpp"

#include "utils/Logger.hpp"

namespace wms::drivers {

DriverError SimulatedI2cDriver::writeRead(std::uint8_t address,
                                          const std::vector<std::uint8_t>& tx,
                                          std::vector<std::uint8_t>& rx,
                                          std::size_t rxLen) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (fault_) {
        return DriverError::HardwareFault;
    }

    auto it = devices_.find(address);
    if (it == devices_.end()) {
        wms::utils::Logger::instance().warning("I2cDriver", "NACK addr", static_cast<int>(address));
        return DriverError::Nack;
    }

    auto& regs = it->second;
    if (!tx.empty()) {
        const std::uint8_t reg = tx[0];
        if (tx.size() > 1 && reg < regs.size()) {
            regs[reg] = tx[1];
        }
    }

    rx.assign(rxLen, 0);
    if (!tx.empty() && tx[0] < regs.size()) {
        for (std::size_t i = 0; i < rxLen && (tx[0] + i) < regs.size(); ++i) {
            rx[i] = regs[tx[0] + i];
        }
    }
    return DriverError::Ok;
}

bool SimulatedI2cDriver::fault() const {
    return fault_;
}

void SimulatedI2cDriver::registerDevice(std::uint8_t address,
                                        std::vector<std::uint8_t> registers) {
    std::lock_guard<std::mutex> lock(mutex_);
    devices_[address] = std::move(registers);
}

void SimulatedI2cDriver::injectFault(bool fault) {
    std::lock_guard<std::mutex> lock(mutex_);
    fault_ = fault;
}

}  // namespace wms::drivers
