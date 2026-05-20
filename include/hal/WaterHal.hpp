#pragma once

#include "drivers/IWaterDriver.hpp"
#include "hal/IWaterHal.hpp"

#include <memory>

namespace wms::hal {

class WaterHal : public IWaterHal {
public:
    explicit WaterHal(std::shared_ptr<drivers::IWaterDriver> driver);

    void startFill() override;
    void stopFill() override;
    void startDrain() override;
    void stopDrain() override;
    utils::WaterLevelLiters level() const override;
    bool fault() const override;

    void tick(utils::Milliseconds deltaMs);

private:
    std::shared_ptr<drivers::IWaterDriver> driver_;
};

}  // namespace wms::hal
