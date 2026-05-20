#pragma once

#include "drivers/IPwmDriver.hpp"

#include <array>
#include <mutex>

namespace wms::drivers {

class SimulatedPwmDriver : public IPwmDriver {
public:
    static constexpr std::size_t kChannels = 4;

    DriverError start(std::uint8_t channel, utils::Rpm frequencyHz,
                      float dutyPercent) override;
    DriverError stop(std::uint8_t channel) override;
    DriverError setDuty(std::uint8_t channel, float dutyPercent) override;
    float currentDuty(std::uint8_t channel) const override;
    bool fault() const override;

    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::array<float, kChannels> duty_{};
    std::array<bool, kChannels> active_{};
    bool fault_{false};
};

}  // namespace wms::drivers
