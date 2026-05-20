#pragma once

#include "utils/Types.hpp"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

namespace wms::services {

using ScheduledTask = std::function<void()>;

struct DelayedTask {
    ScheduledTask task;
    std::chrono::steady_clock::time_point runAt;
};

/// Task scheduler: periodic + delayed tasks on worker threads.
class Scheduler {
public:
    explicit Scheduler(unsigned int workerCount = 1);
    ~Scheduler();

    void start(unsigned int intervalMs);
    void stop();

    void schedulePeriodic(ScheduledTask task);
    void scheduleDelayed(ScheduledTask task, utils::Milliseconds delayMs);
    void scheduleOnce(ScheduledTask task);

    bool running() const;

private:
    void workerLoop(unsigned int intervalMs);

    unsigned int workerCount_;
    std::atomic<bool> running_{false};
    std::vector<std::thread> workers_;
    std::mutex taskMutex_;
    std::condition_variable cv_;
    std::vector<ScheduledTask> periodicTasks_;
    std::priority_queue<DelayedTask, std::vector<DelayedTask>,
                        std::function<bool(const DelayedTask&, const DelayedTask&)>>
        delayedTasks_;
};

}  // namespace wms::services
