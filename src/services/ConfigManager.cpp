#include "services/ConfigManager.hpp"

#include <sstream>

namespace wms::services {

ConfigManager& ConfigManager::instance() {
    static ConfigManager mgr;
    return mgr;
}

void ConfigManager::loadDefaults() {
    std::lock_guard<std::mutex> lock(mutex_);
    config_["tick_interval_ms"] = "100";
    config_["watchdog_timeout_ms"] = "5000";
    config_["default_cycle"] = "Normal";
    config_["log_level"] = "Info";
    config_["simulation_speed"] = "1.0";
}

void ConfigManager::set(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    config_[key] = value;
}

std::string ConfigManager::get(const std::string& key, const std::string& defaultValue) const {
    std::lock_guard<std::mutex> lock(mutex_);
    const auto it = config_.find(key);
    return it != config_.end() ? it->second : defaultValue;
}

utils::Milliseconds ConfigManager::tickIntervalMs() const {
    return static_cast<utils::Milliseconds>(std::stoull(get("tick_interval_ms", "100")));
}

utils::Milliseconds ConfigManager::watchdogTimeoutMs() const {
    return static_cast<utils::Milliseconds>(std::stoull(get("watchdog_timeout_ms", "5000")));
}

utils::CycleType ConfigManager::defaultCycle() const {
    const auto name = get("default_cycle", "Normal");
    if (name == "Quick") return utils::CycleType::Quick;
    if (name == "Heavy") return utils::CycleType::Heavy;
    if (name == "Delicate") return utils::CycleType::Delicate;
    return utils::CycleType::Normal;
}

}  // namespace wms::services
