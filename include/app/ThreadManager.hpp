#pragma once
#include <atomic>
#include <functional>
#include <thread>
#include <vector>

namespace wms::app {

/// Manages dedicated subsystem threads with cooperative shutdown.
class ThreadManager {
public:
    using Task = std::function<void()>;

    void start();
    void startSensorThread(Task task, unsigned int intervalMs);
    void startMotorThread(Task task, unsigned int intervalMs);
    void startLoggerThread(Task task, unsigned int intervalMs);
    void startSchedulerThread(Task task, unsigned int intervalMs);

    void shutdown();

    bool running() const;

private:
    void spawn(const char* name, Task task, unsigned int intervalMs);

    std::atomic<bool> running_{false};
    std::vector<std::thread> threads_;
};

}  // namespace wms::app
