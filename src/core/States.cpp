#include "core/States.hpp"

#include "utils/Logger.hpp"

namespace wms::core {

namespace {
constexpr utils::Milliseconds kFillTimeoutMs = 30000;
constexpr utils::Milliseconds kHeatTimeoutMs = 60000;
constexpr utils::Milliseconds kWashMs = 8000;
constexpr utils::Milliseconds kRinseMs = 6000;
constexpr utils::Milliseconds kSpinMs = 6000;

void safeStop(WashingMachineContext& ctx) {
    ctx.hal().motor->stop();
    ctx.hal().heater->heatOff();
    ctx.hal().pump->stopFill();
    ctx.hal().pump->stopDrain();
}

bool toError(WashingMachineContext& ctx, FaultCode code, const char* msg) {
    ctx.setFault(code, msg);
    ctx.requestTransition(WashingMachineStateId::Error);
    return true;
}

bool handleFaultEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (event == utils::SystemEvent::FaultDetected || ctx.faultActive()) {
        ctx.requestTransition(WashingMachineStateId::Error);
        return true;
    }
    if (event == utils::SystemEvent::StopRequested) {
        safeStop(ctx);
        ctx.requestTransition(WashingMachineStateId::Idle);
        return true;
    }
    return false;
}
}  // namespace

// IDLE
WashingMachineStateId IdleState::id() const { return WashingMachineStateId::Idle; }
void IdleState::onEnter(WashingMachineContext& ctx) {
    safeStop(ctx);
    ctx.hal().doorLock->unlock();
    ctx.clearFault();
    utils::Logger::instance().info("IDLE", "System ready");
}
void IdleState::onExit(WashingMachineContext&) {}
void IdleState::onTick(WashingMachineContext&, utils::Milliseconds) {}
void IdleState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (event == utils::SystemEvent::StartRequested) {
        if (!ctx.hal().doorLock->doorClosed()) {
            toError(ctx, FaultCode::DoorOpen, "Door open");
            return;
        }
        ctx.hal().doorLock->lock();
        ctx.requestTransition(WashingMachineStateId::FillWater);
    }
}

// FILL_WATER
WashingMachineStateId FillWaterState::id() const { return WashingMachineStateId::FillWater; }
void FillWaterState::onEnter(WashingMachineContext& ctx) {
    utils::Logger::instance().info("FILL_WATER", "Filling drum");
    ctx.hal().pump->startFill();
}
void FillWaterState::onExit(WashingMachineContext& ctx) { ctx.hal().pump->stopFill(); }
void FillWaterState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    if (ctx.hal().pump->level() >= ctx.targetWaterLevel()) {
        ctx.requestTransition(WashingMachineStateId::HeatWater);
    } else if (ctx.stateElapsedMs() > kFillTimeoutMs) {
        toError(ctx, FaultCode::WaterInletFailure, "Fill timeout");
    }
}
void FillWaterState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (handleFaultEvent(ctx, event)) return;
    if (event == utils::SystemEvent::WaterLevelReached) {
        ctx.requestTransition(WashingMachineStateId::HeatWater);
    }
}

// HEAT_WATER
WashingMachineStateId HeatWaterState::id() const { return WashingMachineStateId::HeatWater; }
void HeatWaterState::onEnter(WashingMachineContext& ctx) {
    utils::Logger::instance().info("HEAT_WATER", "Heating");
    ctx.hal().heater->heatOn();
}
void HeatWaterState::onExit(WashingMachineContext& ctx) { ctx.hal().heater->heatOff(); }
void HeatWaterState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    if (ctx.hal().heater->temperature() >= ctx.targetTemperature()) {
        ctx.requestTransition(WashingMachineStateId::Wash);
    } else if (ctx.stateElapsedMs() > kHeatTimeoutMs) {
        toError(ctx, FaultCode::HeaterFailure, "Heat timeout");
    }
}
void HeatWaterState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (handleFaultEvent(ctx, event)) return;
    if (event == utils::SystemEvent::TemperatureReached) {
        ctx.requestTransition(WashingMachineStateId::Wash);
    }
}

// WASH
WashingMachineStateId WashState::id() const { return WashingMachineStateId::Wash; }
void WashState::onEnter(WashingMachineContext& ctx) {
    utils::Logger::instance().info("WASH", "Washing");
    ctx.hal().motor->start(ctx.washRpm());
}
void WashState::onExit(WashingMachineContext& ctx) { ctx.hal().motor->stop(); }
void WashState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    if (ctx.stateElapsedMs() >= kWashMs) {
        ctx.requestTransition(WashingMachineStateId::Rinse);
    }
}
void WashState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (handleFaultEvent(ctx, event)) return;
    if (event == utils::SystemEvent::WashComplete) {
        ctx.requestTransition(WashingMachineStateId::Rinse);
    }
}

// RINSE (includes drain phase)
WashingMachineStateId RinseState::id() const { return WashingMachineStateId::Rinse; }
void RinseState::onEnter(WashingMachineContext& ctx) {
    utils::Logger::instance().info("RINSE", "Rinse + drain");
    ctx.hal().pump->startDrain();
    ctx.hal().motor->start(ctx.washRpm() / 2);
}
void RinseState::onExit(WashingMachineContext& ctx) {
    ctx.hal().pump->stopDrain();
    ctx.hal().motor->stop();
}
void RinseState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    const bool drained = ctx.hal().pump->level() <= 2.0f;
    if (drained && ctx.stateElapsedMs() >= kRinseMs) {
        ctx.requestTransition(WashingMachineStateId::Spin);
    }
}
void RinseState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    handleFaultEvent(ctx, event);
}

// SPIN
WashingMachineStateId SpinState::id() const { return WashingMachineStateId::Spin; }
void SpinState::onEnter(WashingMachineContext& ctx) {
    utils::Logger::instance().info("SPIN", "High-speed spin");
    ctx.hal().motor->start(ctx.spinRpm());
}
void SpinState::onExit(WashingMachineContext& ctx) { ctx.hal().motor->stop(); }
void SpinState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    if (ctx.stateElapsedMs() >= kSpinMs) {
        ctx.requestTransition(WashingMachineStateId::Complete);
    }
}
void SpinState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (handleFaultEvent(ctx, event)) return;
    if (event == utils::SystemEvent::SpinComplete) {
        ctx.requestTransition(WashingMachineStateId::Complete);
    }
}

// COMPLETE
WashingMachineStateId CompleteState::id() const { return WashingMachineStateId::Complete; }
void CompleteState::onEnter(WashingMachineContext& ctx) {
    safeStop(ctx);
    ctx.hal().doorLock->unlock();
    utils::Logger::instance().info("COMPLETE", "Cycle finished");
}
void CompleteState::onExit(WashingMachineContext&) {}
void CompleteState::onTick(WashingMachineContext& ctx, utils::Milliseconds) {
    if (ctx.stateElapsedMs() > 3000) {
        ctx.requestTransition(WashingMachineStateId::Idle);
    }
}
void CompleteState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (event == utils::SystemEvent::StopRequested) {
        ctx.requestTransition(WashingMachineStateId::Idle);
    }
}

// ERROR
WashingMachineStateId ErrorState::id() const { return WashingMachineStateId::Error; }
void ErrorState::onEnter(WashingMachineContext& ctx) {
    safeStop(ctx);
    ctx.hal().doorLock->unlock();
    const auto f = ctx.activeFault();
    utils::Logger::instance().critical("ERROR", toString(f.code), f.description);
}
void ErrorState::onExit(WashingMachineContext&) {}
void ErrorState::onTick(WashingMachineContext&, utils::Milliseconds) {}
void ErrorState::onEvent(WashingMachineContext& ctx, utils::SystemEvent event) {
    if (event == utils::SystemEvent::FaultCleared || event == utils::SystemEvent::StopRequested) {
        ctx.clearFault();
        ctx.requestTransition(WashingMachineStateId::Idle);
    }
}

void StateFactory::registerAll(StateMachine& machine) {
    machine.registerState(std::make_unique<IdleState>());
    machine.registerState(std::make_unique<FillWaterState>());
    machine.registerState(std::make_unique<HeatWaterState>());
    machine.registerState(std::make_unique<WashState>());
    machine.registerState(std::make_unique<RinseState>());
    machine.registerState(std::make_unique<SpinState>());
    machine.registerState(std::make_unique<CompleteState>());
    machine.registerState(std::make_unique<ErrorState>());
}

}  // namespace wms::core
