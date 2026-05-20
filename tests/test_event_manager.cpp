#include "services/EventManager.hpp"

#include <atomic>
#include <cassert>
#include <iostream>

int main() {
    auto& em = wms::services::EventManager::instance();
    std::atomic<int> count{0};

    em.subscribe([&](wms::utils::SystemEvent e) {
        if (e == wms::utils::SystemEvent::StartRequested) {
            ++count;
        }
    });

    em.publish(wms::utils::SystemEvent::StartRequested);
    em.processQueue();

    assert(count == 1);
    std::cout << "test_event_manager: PASSED\n";
    return 0;
}
