#pragma once

#include "drivers/IUartDriver.hpp"

#include <deque>
#include <mutex>

namespace wms::drivers {

class SimulatedUartDriver : public IUartDriver {
public:
    DriverError open(std::uint32_t baudRate) override;
    void close() override;
    DriverError write(const std::vector<std::uint8_t>& data) override;
    DriverError read(std::vector<std::uint8_t>& data, std::size_t maxBytes) override;
    bool fault() const override;

private:
    mutable std::mutex mutex_;
    bool open_{false};
    std::uint32_t baud_{115200};
    std::deque<std::uint8_t> rxBuffer_;
    bool fault_{false};
};
}  // namespace wms::drivers
