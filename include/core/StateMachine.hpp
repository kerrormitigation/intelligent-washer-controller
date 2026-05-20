#pragma once

#include "core/IState.hpp"
#include "core/WashingMachineContext.hpp"
#include "core/WashingMachineStateId.hpp"

#include <map>
#include <memory>
#include <mutex>

namespace wms::core {

/// Thread-safe finite state machine orchestrating wash cycle states.
class StateMachine {
public:
    explicit StateMachine(std::shared_ptr<WashingMachineContext> context);

    void registerState(std::unique_ptr<IState> state);
    void start(WashingMachineStateId initial);
    void stop();

    void tick(utils::Milliseconds deltaMs);
    void dispatchEvent(utils::SystemEvent event);

    WashingMachineStateId currentStateId() const;
    bool running() const;

private:
    void transitionTo(WashingMachineStateId next);

    std::shared_ptr<WashingMachineContext> context_;
    std::map<WashingMachineStateId, std::unique_ptr<IState>> states_;
    IState* current_{nullptr};
    WashingMachineStateId currentId_{WashingMachineStateId::Idle};
    mutable std::mutex mutex_;
    bool running_{false};
};

}  // namespace wms::core
