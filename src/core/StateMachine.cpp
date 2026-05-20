#include "core/StateMachine.hpp"

#include "core/TransitionValidator.hpp"
#include "utils/Logger.hpp"

namespace wms::core {

StateMachine::StateMachine(std::shared_ptr<WashingMachineContext> context)
    : context_(std::move(context)) {}

void StateMachine::registerState(std::unique_ptr<IState> state) {
    states_[state->id()] = std::move(state);
}

void StateMachine::start(WashingMachineStateId initial) {
    std::lock_guard<std::mutex> lock(mutex_);
    running_ = true;
    transitionTo(initial);
}

void StateMachine::stop() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (current_) {
        current_->onExit(*context_);
        current_ = nullptr;
    }
    currentId_ = WashingMachineStateId::Idle;
    running_ = false;
}

void StateMachine::tick(utils::Milliseconds deltaMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!running_ || !current_) {
        return;
    }
    current_->onTick(*context_, deltaMs);

    if (const auto pending = context_->pendingTransition()) {
        if (*pending != currentId_) {
            transitionTo(*pending);
        }
        context_->clearPendingTransition();
    }
}

void StateMachine::dispatchEvent(utils::SystemEvent event) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!running_ || !current_) {
        return;
    }
    current_->onEvent(*context_, event);
}

WashingMachineStateId StateMachine::currentStateId() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return currentId_;
}

bool StateMachine::running() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return running_;
}

void StateMachine::transitionTo(WashingMachineStateId next) {
    if (!TransitionValidator::canTransition(currentId_, next)) {
        utils::Logger::instance().error("StateMachine", "Invalid transition",
                                        toString(currentId_), "->", toString(next));
        return;
    }

    auto it = states_.find(next);
    if (it == states_.end()) {
        utils::Logger::instance().error("StateMachine", "Unknown state");
        return;
    }

    const WashingMachineStateId from = currentId_;
    if (current_) {
        current_->onExit(*context_);
    }

    current_ = it->second.get();
    currentId_ = next;
    context_->resetStateTimer();
    current_->onEnter(*context_);
    context_->notifyStateChanged(from, next);

    utils::Logger::instance().info("StateMachine", toString(from), "->", toString(next));
}

}  // namespace wms::core
