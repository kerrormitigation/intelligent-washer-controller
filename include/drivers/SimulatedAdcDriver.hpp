#pragma once

#include "drivers/IAdcDriver.hpp"

#include <array>
#include <mutex>

namespace wms::drivers {

class SimulatedAdcDriver : public IAdcDriver {
public:
    static constexpr std::size_t kChannels = 8;
    static constexpr std::uint16_t kMaxRaw = 4095;

    DriverError readChannel(std::uint8_t channel, std::uint16_t& raw) const override;
    float toVoltage(std::uint16_t raw) const override;
    bool fault() const override;

    void setChannelValue(std::uint8_t channel, std::uint16_t raw);
    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::array<std::uint16_t, kChannels> values_{};
    bool fault_{false};
};

}  // namespace wms::drivers
