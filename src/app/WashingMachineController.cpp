#include "app/WashingMachineController.hpp"

#include "core/States.hpp"
#include "services/ConfigManager.hpp"
#include "services/Diagnostics.hpp"
#include "services/EventManager.hpp"
#include "utils/Logger.hpp"

#include <chrono>

namespace wms::app {

WashingMachineController::WashingMachineController() = default;

WashingMachineController::~WashingMachineController() {
    shutdown();
}

void WashingMachineController::initialize() {
    if (initialized_) {
        return;
    }

    auto& cfg = services::ConfigManager::instance();
    cfg.loadDefaults();

    utils::Logger::instance().setLevel(utils::LogLevel::Info);
    utils::Logger::instance().startAsyncWorker();

    hal_ = hal::HalFactory::createSimulated();
    context_ = std::make_shared<core::WashingMachineContext>(hal_);
    stateMachine_ = std::make_unique<core::StateMachine>(context_);
    faultDetector_ = std::make_unique<core::FaultDetector>(context_);
    core::StateFactory::registerAll(*stateMachine_);
    stateMachine_->start(core::WashingMachineStateId::Idle);

    watchdog_ = std::make_unique<services::Watchdog>(cfg.watchdogTimeoutMs());
    watchdog_->start([this] { onWatchdogTimeout(); }, [this] {
        utils::Logger::instance().info("Watchdog", "Recovery attempt");
        watchdog_->kick();
        return !context_->faultActive();
    });

    scheduler_ = std::make_unique<services::Scheduler>(1);
    scheduler_->schedulePeriodic([this] { controlLoopTick(); });
    scheduler_->start(static_cast<unsigned int>(cfg.tickIntervalMs()));

    services::EventManager::instance().subscribe([this](utils::SystemEvent event) {
        if (stateMachine_) {
            stateMachine_->dispatchEvent(event);
        }
    });
    services::EventManager::instance().startAsyncWorker();

    context_->setStateChangeCallback([](core::WashingMachineStateId, core::WashingMachineStateId to) {
        if (to == core::WashingMachineStateId::Complete) {
            services::Diagnostics::instance().incrementCycles();
        }
        if (to == core::WashingMachineStateId::Error) {
            services::Diagnostics::instance().recordFault();
        }
    });

    threads_ = std::make_unique<ThreadManager>();
    threads_->start();
    const unsigned int tick = static_cast<unsigned int>(cfg.tickIntervalMs());
    threads_->startSensorThread([this] { sensorThreadTask(); }, tick);
    threads_->startMotorThread([this] { /* motor HAL tick in control loop */ }, tick);
    threads_->startLoggerThread([] {
        utils::Logger::instance().startAsyncWorker();
    }, 500);

    initialized_ = true;
    utils::Logger::instance().info("Controller", "Multithreaded system ready");
}

void WashingMachineController::shutdown() {
    if (!initialized_ || shuttingDown_) {
        return;
    }
    shuttingDown_ = true;

    if (threads_) {
        threads_->shutdown();
    }
    services::EventManager::instance().stopAsyncWorker();
    if (scheduler_) {
        scheduler_->stop();
    }
    if (watchdog_) {
        watchdog_->stop();
    }
    if (stateMachine_) {
        stateMachine_->stop();
    }
    utils::Logger::instance().stopAsyncWorker();
    initialized_ = false;
}

void WashingMachineController::startCycle(utils::CycleType cycle) {
    context_->setCycle(cycle);
    services::EventManager::instance().publish(utils::SystemEvent::StartRequested);
    watchdog_->kick();
}

void WashingMachineController::startCycleWithAi() {
    const auto plan = services::WashOptimizer::instance().analyze(
        static_cast<float>(hal_.motor->speed()), hal_.pump->level(), hal_.heater->temperature());
    lastAiPlan_ = plan;
    context_->setCycle(plan.recommendedCycle);
    services::EventManager::instance().publish(utils::SystemEvent::StartRequested);
    watchdog_->kick();
}

void WashingMachineController::pauseCycle() {
    services::EventManager::instance().publish(utils::SystemEvent::PauseRequested);
}

void WashingMachineController::resumeCycle() {
    services::EventManager::instance().publish(utils::SystemEvent::ResumeRequested);
}

void WashingMachineController::stopCycle() {
    services::EventManager::instance().publish(utils::SystemEvent::StopRequested);
}

void WashingMachineController::clearFault() {
    context_->clearFault();
    services::EventManager::instance().publish(utils::SystemEvent::FaultCleared);
}

bool WashingMachineController::isRunning() const {
    return initialized_ && stateMachine_ && stateMachine_->running();
}

core::WashingMachineStateId WashingMachineController::currentState() const {
    return stateMachine_ ? stateMachine_->currentStateId() : core::WashingMachineStateId::Idle;
}

std::string WashingMachineController::diagnosticsReport() const {
    return services::Diagnostics::instance().report();
}

services::AiWashPlan WashingMachineController::lastAiPlan() const {
    return lastAiPlan_;
}

void WashingMachineController::controlLoopTick() {
    if (!initialized_ || shuttingDown_) {
        return;
    }

    static const auto startTime = std::chrono::steady_clock::now();
    const auto deltaMs = services::ConfigManager::instance().tickIntervalMs();

    hal::HalFactory::tickAll(hal_, deltaMs);
    faultDetector_->evaluate();
    stateMachine_->tick(deltaMs);
    watchdog_->check();
    watchdog_->kick();
    services::Diagnostics::instance().incrementLoopTicks();
    services::Diagnostics::instance().setWatchdogResets(watchdog_->resetCount());

    services::DiagnosticSnapshot snap;
    snap.state = stateMachine_->currentStateId();
    snap.fault = context_->activeFault().code;
    snap.waterLevel = hal_.pump->level();
    snap.temperature = hal_.heater->temperature();
    snap.motorRpm = hal_.motor->speed();
    snap.doorClosed = hal_.doorLock->doorClosed();
    snap.uptimeMs = static_cast<unsigned long long>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - startTime)
            .count());
    snap.watchdogResets = watchdog_->resetCount();
    services::Diagnostics::instance().update(snap);
}

void WashingMachineController::sensorThreadTask() {
    const auto readings = hal_.sensor->read();
    if (!readings.doorClosed) {
        services::EventManager::instance().publish(utils::SystemEvent::DoorOpened);
    }
}

void WashingMachineController::motorThreadTask() {
    (void)hal_.motor;
}

void WashingMachineController::onWatchdogTimeout() {
    context_->setFault(core::FaultCode::WatchdogTimeout, "Control loop heartbeat lost");
    services::EventManager::instance().publish(utils::SystemEvent::WatchdogTimeout);
    services::EventManager::instance().publish(utils::SystemEvent::FaultDetected);
}

}  // namespace wms::app
