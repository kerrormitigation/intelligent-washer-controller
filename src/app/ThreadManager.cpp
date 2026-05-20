#include "app/ThreadManager.hpp"

#include "utils/Logger.hpp"

#include <chrono>

namespace wms::app {

void ThreadManager::start() {
    running_ = true;
}

void ThreadManager::spawn(const char* name, Task task, unsigned int intervalMs) {
    threads_.emplace_back([this, name, task = std::move(task), intervalMs] {
        utils::Logger::instance().info("ThreadManager", name, "thread started");
        while (running_) {
            if (task) {
                task();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(intervalMs));
        }
        utils::Logger::instance().info("ThreadManager", name, "thread stopped");
    });
}

void ThreadManager::startSensorThread(Task task, unsigned int intervalMs) {
    spawn("Sensor", std::move(task), intervalMs);
}

void ThreadManager::startMotorThread(Task task, unsigned int intervalMs) {
    spawn("Motor", std::move(task), intervalMs);
}

void ThreadManager::startLoggerThread(Task task, unsigned int intervalMs) {
    spawn("Logger", std::move(task), intervalMs);
}

void ThreadManager::startSchedulerThread(Task task, unsigned int intervalMs) {
    spawn("Scheduler", std::move(task), intervalMs);
}

void ThreadManager::shutdown() {
    running_ = false;
    for (auto& t : threads_) {
        if (t.joinable()) {
            t.join();
        }
    }
    threads_.clear();
}

bool ThreadManager::running() const {
    return running_;
}

}  // namespace wms::app
