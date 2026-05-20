#include "services/Scheduler.hpp"

namespace wms::services {

Scheduler::Scheduler(unsigned int workerCount)
    : workerCount_(workerCount > 0 ? workerCount : 1),
      delayedTasks_([](const DelayedTask& a, const DelayedTask& b) {
          return a.runAt > b.runAt;
      }) {}

Scheduler::~Scheduler() {
    stop();
}

void Scheduler::start(unsigned int intervalMs) {
    if (running_) {
        return;
    }
    running_ = true;
    for (unsigned int i = 0; i < workerCount_; ++i) {
        workers_.emplace_back([this, intervalMs] { workerLoop(intervalMs); });
    }
}

void Scheduler::stop() {
    if (!running_) {
        return;
    }
    running_ = false;
    cv_.notify_all();
    for (auto& w : workers_) {
        if (w.joinable()) {
            w.join();
        }
    }
    workers_.clear();
}

void Scheduler::schedulePeriodic(ScheduledTask task) {
    std::lock_guard<std::mutex> lock(taskMutex_);
    periodicTasks_.push_back(std::move(task));
}

void Scheduler::scheduleDelayed(ScheduledTask task, utils::Milliseconds delayMs) {
    std::lock_guard<std::mutex> lock(taskMutex_);
    delayedTasks_.push(
        {std::move(task), std::chrono::steady_clock::now() + std::chrono::milliseconds(delayMs)});
    cv_.notify_one();
}

void Scheduler::scheduleOnce(ScheduledTask task) {
    scheduleDelayed(std::move(task), 0);
}

bool Scheduler::running() const {
    return running_;
}

void Scheduler::workerLoop(unsigned int intervalMs) {
    while (running_) {
        std::vector<ScheduledTask> periodic;
        {
            std::lock_guard<std::mutex> lock(taskMutex_);
            periodic = periodicTasks_;
            const auto now = std::chrono::steady_clock::now();
            while (!delayedTasks_.empty() && delayedTasks_.top().runAt <= now) {
                auto dt = delayedTasks_.top();
                delayedTasks_.pop();
                if (dt.task) {
                    dt.task();
                }
            }
        }
        for (const auto& t : periodic) {
            if (t) {
                t();
            }
        }
        std::unique_lock<std::mutex> lock(taskMutex_);
        cv_.wait_for(lock, std::chrono::milliseconds(intervalMs), [this] { return !running_; });
    }
}

}  // namespace wms::services
