#pragma once

#include "drivers/DriverTypes.hpp"

#include <cstddef>
#include <vector>

namespace wms::drivers {

/// Simulated UART for diagnostics / host communication.
class IUartDriver {
public:
    virtual ~IUartDriver() = default;

    virtual DriverError open(std::uint32_t baudRate) = 0;
    virtual void close() = 0;
    virtual DriverError write(const std::vector<std::uint8_t>& data) = 0;
    virtual DriverError read(std::vector<std::uint8_t>& data, std::size_t maxBytes) = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::drivers
