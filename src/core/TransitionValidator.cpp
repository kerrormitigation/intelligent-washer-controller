#include "core/TransitionValidator.hpp"

#include <set>
#include <utility>

namespace wms::core {

bool TransitionValidator::canTransition(WashingMachineStateId from, WashingMachineStateId to) {
    if (from == to) {
        return true;
    }
    if (to == WashingMachineStateId::Error) {
        return true;
    }

    static const std::set<std::pair<WashingMachineStateId, WashingMachineStateId>> allowed = {
        {WashingMachineStateId::Idle, WashingMachineStateId::FillWater},
        {WashingMachineStateId::FillWater, WashingMachineStateId::HeatWater},
        {WashingMachineStateId::HeatWater, WashingMachineStateId::Wash},
        {WashingMachineStateId::Wash, WashingMachineStateId::Rinse},
        {WashingMachineStateId::Rinse, WashingMachineStateId::Spin},
        {WashingMachineStateId::Spin, WashingMachineStateId::Complete},
        {WashingMachineStateId::Complete, WashingMachineStateId::Idle},
        {WashingMachineStateId::Error, WashingMachineStateId::Idle},
        {WashingMachineStateId::Idle, WashingMachineStateId::Idle},
    };

    return allowed.count({from, to}) > 0;
}

}  // namespace wms::core
