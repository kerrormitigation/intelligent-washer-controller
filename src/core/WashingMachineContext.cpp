#include "core/WashingMachineContext.hpp"

namespace wms::core {

WashingMachineContext::WashingMachineContext(hal::HalBundle hal)
    : hal_(std::move(hal)), stateEnterTime_(std::chrono::steady_clock::now()) {}

hal::HalBundle& WashingMachineContext::hal() {
    return hal_;
}

const hal::HalBundle& WashingMachineContext::hal() const {
    return hal_;
}

utils::CycleType WashingMachineContext::cycle() const {
    return cycle_;
}

void WashingMachineContext::setCycle(utils::CycleType cycle) {
    cycle_ = cycle;
    switch (cycle) {
        case utils::CycleType::Quick:
            targetWaterLevel_ = 20.0f;
            targetTemperature_ = 30.0f;
            washRpm_ = 50;
            spinRpm_ = 600;
            break;
        case utils::CycleType::Heavy:
            targetWaterLevel_ = 40.0f;
            targetTemperature_ = 60.0f;
            washRpm_ = 70;
            spinRpm_ = 1000;
            break;
        case utils::CycleType::Delicate:
            targetWaterLevel_ = 25.0f;
            targetTemperature_ = 30.0f;
            washRpm_ = 30;
            spinRpm_ = 400;
            break;
        case utils::CycleType::Normal:
        default:
            targetWaterLevel_ = 30.0f;
            targetTemperature_ = 40.0f;
            washRpm_ = 60;
            spinRpm_ = 800;
            break;
    }
}

float WashingMachineContext::targetWaterLevel() const {
    return targetWaterLevel_;
}

float WashingMachineContext::targetTemperature() const {
    return targetTemperature_;
}

utils::Rpm WashingMachineContext::washRpm() const {
    return washRpm_;
}

utils::Rpm WashingMachineContext::spinRpm() const {
    return spinRpm_;
}

utils::Milliseconds WashingMachineContext::stateElapsedMs() const {
    const auto now = std::chrono::steady_clock::now();
    return static_cast<utils::Milliseconds>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now - stateEnterTime_).count());
}

void WashingMachineContext::resetStateTimer() {
    stateEnterTime_ = std::chrono::steady_clock::now();
}

bool WashingMachineContext::faultActive() const {
    std::lock_guard<std::mutex> lock(faultMutex_);
    return fault_.active;
}

FaultRecord WashingMachineContext::activeFault() const {
    std::lock_guard<std::mutex> lock(faultMutex_);
    return fault_;
}

void WashingMachineContext::setFault(FaultCode code, const std::string& description) {
    std::lock_guard<std::mutex> lock(faultMutex_);
    fault_ = {code, description, true};
}

void WashingMachineContext::clearFault() {
    std::lock_guard<std::mutex> lock(faultMutex_);
    fault_ = {FaultCode::None, "", false};
}

void WashingMachineContext::requestTransition(WashingMachineStateId next) {
    std::lock_guard<std::mutex> lock(pendingMutex_);
    pending_ = next;
    hasPending_ = true;
}

std::optional<WashingMachineStateId> WashingMachineContext::pendingTransition() const {
    std::lock_guard<std::mutex> lock(pendingMutex_);
    if (!hasPending_) {
        return std::nullopt;
    }
    return pending_;
}

void WashingMachineContext::clearPendingTransition() {
    std::lock_guard<std::mutex> lock(pendingMutex_);
    hasPending_ = false;
}

void WashingMachineContext::setStateChangeCallback(StateChangeCallback cb) {
    std::lock_guard<std::mutex> lock(callbackMutex_);
    stateChangeCb_ = std::move(cb);
}

void WashingMachineContext::notifyStateChanged(WashingMachineStateId from,
                                               WashingMachineStateId to) {
    std::lock_guard<std::mutex> lock(callbackMutex_);
    if (stateChangeCb_) {
        stateChangeCb_(from, to);
    }
}

}  // namespace wms::core
