#pragma once

#include "app/ThreadManager.hpp"
#include "core/FaultDetector.hpp"
#include "core/StateMachine.hpp"
#include "core/WashingMachineContext.hpp"
#include "hal/HalFactory.hpp"
#include "services/Scheduler.hpp"
#include "services/WashOptimizer.hpp"
#include "services/Watchdog.hpp"

#include <atomic>
#include <memory>

namespace wms::app {

/// Facade orchestrating HAL, state machine, services, and worker threads.
class WashingMachineController {
public:
    WashingMachineController();
    ~WashingMachineController();

    void initialize();
    void shutdown();

    void startCycle(utils::CycleType cycle);
    void startCycleWithAi();
    void pauseCycle();
    void resumeCycle();
    void stopCycle();
    void clearFault();

    bool isRunning() const;
    core::WashingMachineStateId currentState() const;
    std::string diagnosticsReport() const;
    services::AiWashPlan lastAiPlan() const;

private:
    void controlLoopTick();
    void sensorThreadTask();
    void motorThreadTask();
    void onWatchdogTimeout();

    hal::HalBundle hal_;
    std::shared_ptr<core::WashingMachineContext> context_;
    std::unique_ptr<core::StateMachine> stateMachine_;
    std::unique_ptr<core::FaultDetector> faultDetector_;
    std::unique_ptr<services::Scheduler> scheduler_;
    std::unique_ptr<services::Watchdog> watchdog_;
    std::unique_ptr<ThreadManager> threads_;

    services::AiWashPlan lastAiPlan_{};
    std::atomic<bool> initialized_{false};
    std::atomic<bool> shuttingDown_{false};
};

}  // namespace wms::app
