#pragma once

#include "core/FaultTypes.hpp"
#include "core/WashingMachineStateId.hpp"
#include "hal/HalFactory.hpp"
#include "utils/Types.hpp"

#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>

namespace wms::core {

class StateMachine;

/// Shared runtime context passed to all states (hardware refs, timers, config).
class WashingMachineContext {
public:
    explicit WashingMachineContext(hal::HalBundle hal);

    hal::HalBundle& hal();
    const hal::HalBundle& hal() const;

    utils::CycleType cycle() const;
    void setCycle(utils::CycleType cycle);

    float targetWaterLevel() const;
    float targetTemperature() const;
    utils::Rpm washRpm() const;
    utils::Rpm spinRpm() const;

    utils::Milliseconds stateElapsedMs() const;
    void resetStateTimer();

    bool faultActive() const;
    FaultRecord activeFault() const;
    void setFault(FaultCode code, const std::string& description);
    void clearFault();

    void requestTransition(WashingMachineStateId next);
    std::optional<WashingMachineStateId> pendingTransition() const;
    void clearPendingTransition();

    using StateChangeCallback = std::function<void(WashingMachineStateId, WashingMachineStateId)>;
    void setStateChangeCallback(StateChangeCallback cb);

    void notifyStateChanged(WashingMachineStateId from, WashingMachineStateId to);

private:
    hal::HalBundle hal_;
    utils::CycleType cycle_{utils::CycleType::Normal};

    float targetWaterLevel_{30.0f};
    float targetTemperature_{40.0f};
    utils::Rpm washRpm_{60};
    utils::Rpm spinRpm_{800};

    std::chrono::steady_clock::time_point stateEnterTime_;
    mutable std::mutex faultMutex_;
    FaultRecord fault_{FaultCode::None, "", false};

    std::atomic<bool> hasPending_{false};
    WashingMachineStateId pending_{WashingMachineStateId::Idle};
    mutable std::mutex pendingMutex_;
    std::mutex callbackMutex_;
    StateChangeCallback stateChangeCb_;
};

}  // namespace wms::core
