#pragma once

#include "drivers/IAdcDriver.hpp"
#include "drivers/IGpioDriver.hpp"
#include "hal/HalResult.hpp"
#include "utils/Types.hpp"

#include <memory>

namespace wms::hal {

/// Pump / valve HAL controlling fill and drain via GPIO; level via ADC.
class PumpHal {
public:
    PumpHal(std::shared_ptr<drivers::IGpioDriver> gpio,
            std::shared_ptr<drivers::IAdcDriver> adc,
            std::uint8_t inletPin, std::uint8_t drainPin, std::uint8_t levelAdcChannel);

    HalResult startFill();
    HalResult stopFill();
    HalResult startDrain();
    HalResult stopDrain();
    utils::WaterLevelLiters level() const;
    bool fault() const;

    void simulateTick(utils::Milliseconds deltaMs);

private:
    std::shared_ptr<drivers::IGpioDriver> gpio_;
    std::shared_ptr<drivers::IAdcDriver> adc_;
    std::uint8_t inletPin_;
    std::uint8_t drainPin_;
    std::uint8_t levelChannel_;
    float simulatedLevel_{0.0f};
    bool filling_{false};
    bool draining_{false};
};

}  // namespace wms::hal
