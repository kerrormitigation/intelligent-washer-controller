#pragma once

#include "drivers/IHeaterDriver.hpp"

#include <atomic>
#include <mutex>

namespace wms::drivers {

/// Simulated resistive heater with thermal inertia model.
class SimulatedHeaterDriver : public IHeaterDriver {
public:
    void enable() override;
    void disable() override;
    utils::TemperatureCelsius temperature() const override;
    void simulateTick(utils::Milliseconds deltaMs) override;
    bool hasFault() const override;

    void setAmbient(utils::TemperatureCelsius ambient);
    void injectFault(bool fault);

private:
    mutable std::mutex mutex_;
    std::atomic<bool> enabled_{false};
    std::atomic<bool> fault_{false};
    utils::TemperatureCelsius temp_{20.0f};
    utils::TemperatureCelsius ambient_{20.0f};
};

}  // namespace wms::drivers
