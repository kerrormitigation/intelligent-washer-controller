#include "services/Watchdog.hpp"

#include "utils/Logger.hpp"

namespace wms::services {

Watchdog::Watchdog(utils::Milliseconds timeoutMs) : timeoutMs_(timeoutMs) {}

void Watchdog::start(WatchdogCallback onTimeout, RecoveryCallback onRecover) {
    std::lock_guard<std::mutex> lock(mutex_);
    onTimeout_ = std::move(onTimeout);
    onRecover_ = std::move(onRecover);
    running_ = true;
    tripped_ = false;
    lastKick_ = std::chrono::steady_clock::now();
    utils::Logger::instance().info("Watchdog", "Started timeout", timeoutMs_, "ms");
}

void Watchdog::stop() {
    std::lock_guard<std::mutex> lock(mutex_);
    running_ = false;
}

void Watchdog::kick() {
    std::lock_guard<std::mutex> lock(mutex_);
    lastKick_ = std::chrono::steady_clock::now();
    if (tripped_ && onRecover_ && onRecover_()) {
        tripped_ = false;
        running_ = true;
        utils::Logger::instance().info("Watchdog", "Recovered after reset");
    }
}

void Watchdog::check() {
    if (!running_ || tripped_) {
        return;
    }

    WatchdogCallback timeoutCb;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto elapsed = std::chrono::steady_clock::now() - lastKick_;
        if (elapsed > std::chrono::milliseconds(timeoutMs_)) {
            tripped_ = true;
            running_ = false;
            timeoutCb = onTimeout_;
            utils::Logger::instance().critical("Watchdog", "TIMEOUT - triggering safe shutdown");
        }
    }
    if (timeoutCb) {
        simulateReset();
        timeoutCb();
    }
}

bool Watchdog::tripped() const {
    return tripped_;
}

unsigned int Watchdog::resetCount() const {
    return resetCount_;
}

void Watchdog::simulateReset() {
    ++resetCount_;
    utils::Logger::instance().warning("Watchdog", "Simulated MCU reset #", resetCount_.load());
}

}  // namespace wms::services
