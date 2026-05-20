#include "core/FaultDetector.hpp"

namespace wms::core {

FaultDetector::FaultDetector(std::shared_ptr<WashingMachineContext> context)
    : context_(std::move(context)) {}

void FaultDetector::evaluate() {
    if (!context_) {
        return;
    }

    auto& hal = context_->hal();
    const auto sensors = hal.sensor->read();

    if (!sensors.doorClosed) {
        context_->setFault(FaultCode::DoorOpen, "Door open during cycle");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
    if (sensors.overflow) {
        context_->setFault(FaultCode::Overflow, "Overflow");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
    if (sensors.leakDetected) {
        context_->setFault(FaultCode::LeakDetected, "Leak");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
    if (hal.pump->fault()) {
        context_->setFault(FaultCode::WaterInletFailure, "Pump fault");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
    if (hal.heater->fault()) {
        context_->setFault(FaultCode::HeaterFailure, "Heater fault");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
    if (hal.motor->fault()) {
        context_->setFault(FaultCode::MotorFailure, "Motor fault");
        context_->requestTransition(WashingMachineStateId::Error);
        return;
    }
}

}  // namespace wms::core
