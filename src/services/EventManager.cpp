#include "services/EventManager.hpp"

namespace wms::services {

EventManager& EventManager::instance() {
    static EventManager mgr;
    return mgr;
}

EventManager::EventManager() = default;

EventManager::~EventManager() {
    stopAsyncWorker();
}

void EventManager::subscribe(EventHandler handler) {
    std::lock_guard<std::mutex> lock(handlerMutex_);
    handlers_.push_back(std::move(handler));
}

void EventManager::publish(utils::SystemEvent event) {
    queue_.push(event);
}

void EventManager::processQueue() {
    while (auto event = queue_.tryPop()) {
        std::lock_guard<std::mutex> lock(handlerMutex_);
        for (const auto& h : handlers_) {
            if (h) {
                h(*event);
            }
        }
    }
}

void EventManager::startAsyncWorker() {
    if (running_) {
        return;
    }
    running_ = true;
    worker_ = std::thread([this] { workerLoop(); });
}

void EventManager::stopAsyncWorker() {
    running_ = false;
    if (worker_.joinable()) {
        worker_.join();
    }
}

void EventManager::workerLoop() {
    while (running_) {
        if (auto event = queue_.waitPop(100)) {
            std::lock_guard<std::mutex> lock(handlerMutex_);
            for (const auto& h : handlers_) {
                if (h) {
                    h(*event);
                }
            }
        }
    }
    processQueue();
}

}  // namespace wms::services
