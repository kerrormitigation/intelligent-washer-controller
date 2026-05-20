#include "core/StateMachine.hpp"
#include "core/States.hpp"
#include "core/TransitionValidator.hpp"
#include "core/WashingMachineContext.hpp"
#include "hal/HalFactory.hpp"

#include <cassert>
#include <iostream>

int main() {
    auto hal = wms::hal::HalFactory::createSimulated();
    auto ctx = std::make_shared<wms::core::WashingMachineContext>(hal);
    wms::core::StateMachine sm(ctx);
    wms::core::StateFactory::registerAll(sm);
    sm.start(wms::core::WashingMachineStateId::Idle);

    assert(sm.currentStateId() == wms::core::WashingMachineStateId::Idle);
    assert(wms::core::TransitionValidator::canTransition(
        wms::core::WashingMachineStateId::Idle, wms::core::WashingMachineStateId::FillWater));

    ctx->requestTransition(wms::core::WashingMachineStateId::FillWater);
    sm.tick(100);
    assert(sm.currentStateId() == wms::core::WashingMachineStateId::FillWater);

    std::cout << "test_state_machine: PASSED\n";
    return 0;
}
