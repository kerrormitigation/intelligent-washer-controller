#pragma once

#include "utils/Types.hpp"

#include <map>
#include <mutex>
#include <string>

namespace wms::services {

/// Runtime configuration store with thread-safe access.
class ConfigManager {
public:
    static ConfigManager& instance();

    void loadDefaults();
    void set(const std::string& key, const std::string& value);
    std::string get(const std::string& key, const std::string& defaultValue = "") const;

    utils::Milliseconds tickIntervalMs() const;
    utils::Milliseconds watchdogTimeoutMs() const;
    utils::CycleType defaultCycle() const;

private:
    ConfigManager() = default;

    mutable std::mutex mutex_;
    std::map<std::string, std::string> config_;
};

}  // namespace wms::services
