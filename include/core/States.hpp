#pragma once

#include "core/IState.hpp"

namespace wms::core {

class StateFactory {
public:
    static void registerAll(class StateMachine& machine);
};

class IdleState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class FillWaterState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class HeatWaterState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class WashState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class RinseState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class SpinState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class CompleteState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

class ErrorState : public IState {
public:
    WashingMachineStateId id() const override;
    void onEnter(WashingMachineContext& ctx) override;
    void onExit(WashingMachineContext& ctx) override;
    void onTick(WashingMachineContext& ctx, utils::Milliseconds deltaMs) override;
    void onEvent(WashingMachineContext& ctx, utils::SystemEvent event) override;
};

}  // namespace wms::core
