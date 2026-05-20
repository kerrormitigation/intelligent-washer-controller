#pragma once

#include "core/FaultTypes.hpp"
#include "core/WashingMachineStateId.hpp"

#include <atomic>
#include <mutex>
#include <string>

namespace wms::services {

struct DiagnosticSnapshot {
    core::WashingMachineStateId state{core::WashingMachineStateId::Idle};
    core::FaultCode fault{core::FaultCode::None};
    float waterLevel{0.0f};
    float temperature{0.0f};
    unsigned int motorRpm{0};
    bool doorClosed{true};
    unsigned long long uptimeMs{0};
    unsigned int cyclesCompleted{0};
    unsigned int faultCount{0};
    unsigned int watchdogResets{0};
    float cpuLoadPercent{0.0f};
    unsigned long long loopTicks{0};
};

/// Runtime diagnostics, health monitoring, and performance stats.
class Diagnostics {
public:
    static Diagnostics& instance();

    void update(const DiagnosticSnapshot& snapshot);
    void recordFault();
    void setWatchdogResets(unsigned int count);
    void incrementLoopTicks();

    std::string report() const;
    void incrementCycles();
    DiagnosticSnapshot lastSnapshot() const;

private:
    Diagnostics() = default;

    mutable std::mutex mutex_;
    DiagnosticSnapshot snapshot_;
    std::atomic<unsigned long long> loopTicks_{0};
};

}  // namespace wms::services
