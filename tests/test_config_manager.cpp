#include "services/ConfigManager.hpp"

#include <cassert>
#include <iostream>

int main() {
    auto& cfg = wms::services::ConfigManager::instance();
    cfg.loadDefaults();

    assert(cfg.tickIntervalMs() == 100);
    assert(cfg.watchdogTimeoutMs() == 5000);
    assert(cfg.defaultCycle() == wms::utils::CycleType::Normal);

    cfg.set("tick_interval_ms", "200");
    assert(cfg.tickIntervalMs() == 200);

    std::cout << "test_config_manager: PASSED\n";
    return 0;
}
