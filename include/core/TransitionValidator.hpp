#pragma once

#include "core/WashingMachineStateId.hpp"

namespace wms::core {

/// Validates legal state transitions (table-driven).
class TransitionValidator {
public:
    static bool canTransition(WashingMachineStateId from, WashingMachineStateId to);
};

}  // namespace wms::core
