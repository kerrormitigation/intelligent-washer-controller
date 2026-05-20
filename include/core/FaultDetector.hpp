#pragma once

#include "core/FaultTypes.hpp"
#include "core/WashingMachineContext.hpp"

namespace wms::core {

/// Monitors HAL and sensors; raises faults into context (SRP).
class FaultDetector {
public:
    explicit FaultDetector(std::shared_ptr<WashingMachineContext> context);

    void evaluate();

private:
    std::shared_ptr<WashingMachineContext> context_;
};

}  // namespace wms::core
