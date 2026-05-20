#include "services/WashOptimizer.hpp"

#include "utils/Logger.hpp"

#include <sstream>

namespace wms::services {

WashOptimizer& WashOptimizer::instance() {
    static WashOptimizer opt;
    return opt;
}

AiWashPlan WashOptimizer::analyze(float motorCurrentProxy, float waterLevel,
                                  float temperature) const {
    AiWashPlan plan;
    plan.estimatedLoadKg = 2.0f + motorCurrentProxy * 0.05f + waterLevel * 0.02f;

    if (plan.estimatedLoadKg < 3.0f) {
        plan.recommendedCycle = utils::CycleType::Quick;
        plan.optimizedWaterLiters = 20.0f;
        plan.optimizedTempC = 30.0f;
        plan.energyScore = 92.0f;
        plan.rationale = "Light load detected; quick eco cycle recommended.";
    } else if (plan.estimatedLoadKg > 7.0f) {
        plan.recommendedCycle = utils::CycleType::Heavy;
        plan.optimizedWaterLiters = 40.0f;
        plan.optimizedTempC = 60.0f;
        plan.energyScore = 65.0f;
        plan.rationale = "Heavy load; extended wash with higher temperature.";
    } else if (temperature > 50.0f) {
        plan.recommendedCycle = utils::CycleType::Delicate;
        plan.optimizedWaterLiters = 25.0f;
        plan.optimizedTempC = 30.0f;
        plan.energyScore = 85.0f;
        plan.rationale = "Warm ambient; delicate cycle to protect fabrics.";
    } else {
        plan.recommendedCycle = utils::CycleType::Normal;
        plan.optimizedWaterLiters = 30.0f;
        plan.optimizedTempC = 40.0f;
        plan.energyScore = 80.0f;
        plan.rationale = "Balanced load; standard cycle optimal.";
    }

    utils::Logger::instance().info("WashAI", "Load", plan.estimatedLoadKg, "kg |", plan.rationale);
    return plan;
}

}  // namespace wms::services
