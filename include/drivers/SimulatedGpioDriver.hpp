#pragma once

#include "drivers/IGpioDriver.hpp"

#include <array>
#include <mutex>

namespace wms::drivers {

class SimulatedGpioDriver : public IGpioDriver {
public:
    static constexpr std::size_t kPinCount = 32;

    DriverError configure(std::uint8_t pin, GpioMode mode) override;
    DriverError write(std::uint8_t pin, GpioLevel level) override;
    DriverError read(std::uint8_t pin, GpioLevel& level) const override;
    bool fault() const override;

    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::array<GpioMode, kPinCount> modes_{};
    std::array<GpioLevel, kPinCount> levels_{};
    bool fault_{false};
};

}  // namespace wms::drivers
