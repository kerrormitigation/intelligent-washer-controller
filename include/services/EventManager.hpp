#pragma once

#include "utils/ThreadSafeQueue.hpp"
#include "utils/Types.hpp"

#include <atomic>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

namespace wms::services {

using EventHandler = std::function<void(utils::SystemEvent)>;

/// Async pub/sub event bus with dedicated worker thread.
class EventManager {
public:
    static EventManager& instance();

    void subscribe(EventHandler handler);
    void publish(utils::SystemEvent event);
    void processQueue();  // synchronous drain (UI thread)

    void startAsyncWorker();
    void stopAsyncWorker();

private:
    EventManager();
    ~EventManager();

    void workerLoop();

    utils::ThreadSafeQueue<utils::SystemEvent> queue_;
    std::vector<EventHandler> handlers_;
    mutable std::mutex handlerMutex_;
    std::thread worker_;
    std::atomic<bool> running_{false};
};

}  // namespace wms::services
