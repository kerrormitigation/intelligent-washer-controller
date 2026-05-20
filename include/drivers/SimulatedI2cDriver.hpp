#pragma once

#include "drivers/II2cDriver.hpp"

#include <map>
#include <mutex>
#include <vector>

namespace wms::drivers {

/// Simulated I2C with register map per device address.
class SimulatedI2cDriver : public II2cDriver {
public:
    DriverError writeRead(std::uint8_t address, const std::vector<std::uint8_t>& tx,
                          std::vector<std::uint8_t>& rx, std::size_t rxLen) override;
    bool fault() const override;

    void registerDevice(std::uint8_t address, std::vector<std::uint8_t> registers);
    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::map<std::uint8_t, std::vector<std::uint8_t>> devices_;
    bool fault_{false};
};

}  // namespace wms::drivers
