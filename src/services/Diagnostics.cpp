#include "services/Diagnostics.hpp"

#include <iomanip>
#include <sstream>

namespace wms::services {

Diagnostics& Diagnostics::instance() {
    static Diagnostics d;
    return d;
}

void Diagnostics::update(const DiagnosticSnapshot& snapshot) {
    std::lock_guard<std::mutex> lock(mutex_);
    snapshot_ = snapshot;
    snapshot_.loopTicks = loopTicks_.load();
}

void Diagnostics::recordFault() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++snapshot_.faultCount;
}

void Diagnostics::setWatchdogResets(unsigned int count) {
    std::lock_guard<std::mutex> lock(mutex_);
    snapshot_.watchdogResets = count;
}

void Diagnostics::incrementLoopTicks() {
    ++loopTicks_;
}

void Diagnostics::incrementCycles() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++snapshot_.cyclesCompleted;
}

DiagnosticSnapshot Diagnostics::lastSnapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return snapshot_;
}

std::string Diagnostics::report() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ostringstream oss;
    oss << "=== Washing Machine Diagnostics ===\n"
        << "State:           " << core::toString(snapshot_.state) << "\n"
        << "Fault:           " << core::toString(snapshot_.fault) << "\n"
        << "Water (L):       " << std::fixed << std::setprecision(1) << snapshot_.waterLevel << "\n"
        << "Temperature (C): " << snapshot_.temperature << "\n"
        << "Motor RPM:       " << snapshot_.motorRpm << "\n"
        << "Door closed:     " << (snapshot_.doorClosed ? "yes" : "no") << "\n"
        << "Uptime (ms):     " << snapshot_.uptimeMs << "\n"
        << "Loop ticks:      " << snapshot_.loopTicks << "\n"
        << "Cycles done:     " << snapshot_.cyclesCompleted << "\n"
        << "Fault count:     " << snapshot_.faultCount << "\n"
        << "WD resets:       " << snapshot_.watchdogResets << "\n"
        << "CPU load (%):    " << snapshot_.cpuLoadPercent << "\n"
        << "===================================";
    return oss.str();
}

}  // namespace wms::services
