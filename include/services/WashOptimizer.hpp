#pragma once

#include "utils/Types.hpp"

namespace wms::services {

struct AiWashPlan {
    utils::CycleType recommendedCycle{utils::CycleType::Normal};
    float estimatedLoadKg{0.0f};
    float optimizedWaterLiters{30.0f};
    float optimizedTempC{40.0f};
    float energyScore{0.0f};  // 0-100, higher is more efficient
    std::string rationale;
};

/// Simulated AI module for load estimation and wash optimization.
class WashOptimizer {
public:
    static WashOptimizer& instance();

    AiWashPlan analyze(float motorCurrentProxy, float waterLevel, float temperature) const;

private:
    WashOptimizer() = default;
};

}  // namespace wms::services
