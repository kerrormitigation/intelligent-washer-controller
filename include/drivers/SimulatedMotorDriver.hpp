#pragma once

#include "drivers/IMotorDriver.hpp"

#include <atomic>
#include <mutex>

namespace wms::drivers {

/// Simulated brushless drum motor with ramp and fault injection.
class SimulatedMotorDriver : public IMotorDriver {
public:
    void enable() override;
    void disable() override;
    void setSpeedRpm(utils::Rpm rpm) override;
    utils::Rpm currentSpeedRpm() const override;
    bool isRunning() const override;
    bool hasFault() const override;

    void simulateTick(utils::Milliseconds deltaMs);
    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::atomic<bool> enabled_{false};
    std::atomic<bool> fault_{false};
    utils::Rpm targetRpm_{0};
    utils::Rpm currentRpm_{0};
};

}  // namespace wms::drivers
