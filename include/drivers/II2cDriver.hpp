#pragma once

#include "drivers/DriverTypes.hpp"

#include <cstdint>
#include <vector>

namespace wms::drivers {

/// Simulated I2C master for sensor IC access.
class II2cDriver {
public:
    virtual ~II2cDriver() = default;

    virtual DriverError writeRead(std::uint8_t address, const std::vector<std::uint8_t>& tx,
                                  std::vector<std::uint8_t>& rx, std::size_t rxLen) = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::drivers
