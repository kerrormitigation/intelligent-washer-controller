#pragma once

#include "core/WashingMachineStateId.hpp"
#include "utils/Types.hpp"

namespace wms::core {

class WashingMachineContext;

/// State pattern interface for washing machine operational states.
class IState {
public:
    virtual ~IState() = default;

    virtual WashingMachineStateId id() const = 0;
    virtual void onEnter(WashingMachineContext& ctx) = 0;
    virtual void onExit(WashingMachineContext& ctx) = 0;
    virtual void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) = 0;
    virtual void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) = 0;
};

}  // namespace wms::core
