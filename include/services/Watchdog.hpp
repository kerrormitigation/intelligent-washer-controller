#pragma once

#include "utils/Types.hpp"

#include <atomic>
#include <chrono>
#include <functional>
#include <mutex>

namespace wms::services {

using WatchdogCallback = std::function<void()>;
using RecoveryCallback = std::function<bool()>;

/// Industrial watchdog: heartbeat, timeout, simulated reset, recovery.
class Watchdog {
public:
    explicit Watchdog(utils::Milliseconds timeoutMs);

    void start(WatchdogCallback onTimeout, RecoveryCallback onRecover = nullptr);
    void stop();
    void kick();
    void check();

    bool tripped() const;
    unsigned int resetCount() const;
    void simulateReset();

private:
    utils::Milliseconds timeoutMs_;
    std::atomic<bool> tripped_{false};
    std::atomic<bool> running_{false};
    std::atomic<unsigned int> resetCount_{0};
    std::chrono::steady_clock::time_point lastKick_;
    mutable std::mutex mutex_;
    WatchdogCallback onTimeout_;
    RecoveryCallback onRecover_;
};

}  // namespace wms::services
