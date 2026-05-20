#pragma once

#include "drivers/IWaterDriver.hpp"

#include <atomic>
#include <mutex>

namespace wms::drivers {

/// Simulated fill/drain hydraulics with configurable flow rates.
class SimulatedWaterDriver : public IWaterDriver {
public:
    explicit SimulatedWaterDriver(float fillRateLps = 0.05f, float drainRateLps = 0.08f);

    void openInlet() override;
    void closeInlet() override;
    void openDrain() override;
    void closeDrain() override;
    utils::WaterLevelLiters level() const override;
    void simulateTick(utils::Milliseconds deltaMs) override;
    bool inletFault() const override;
    bool drainFault() const override;

    void setLevel(utils::WaterLevelLiters level);
    void injectInletFault(bool fault);
    void injectDrainFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::atomic<bool> inletOpen_{false};
    std::atomic<bool> drainOpen_{false};
    std::atomic<bool> inletFault_{false};
    std::atomic<bool> drainFault_{false};
    float fillRateLps_;
    float drainRateLps_;
    utils::WaterLevelLiters level_{0.0f};
    static constexpr utils::WaterLevelLiters kMaxLevel = 50.0f;
};

}  // namespace wms::drivers
