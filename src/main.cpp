#include "app/WashingMachineController.hpp"
#include "utils/Logger.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

namespace {
std::atomic<bool> g_running{true};

void signalHandler(int) { g_running = false; }

void printBanner() {
    std::cout << R"(
╔══════════════════════════════════════════════════════════╗
║  Industrial Washing Machine System v2.0  (C++17)         ║
║  Embedded Drivers | HAL | State Machine | Multithreaded  ║
╚══════════════════════════════════════════════════════════╝
)" << '\n';
}

void printHelp() {
    std::cout <<
        "\nCommands:\n"
        "  demo              - Run automated Normal cycle\n"
        "  start [cycle]     - quick|normal|heavy|delicate\n"
        "  ai-start          - AI-optimized cycle selection\n"
        "  stop              - Stop cycle\n"
        "  status            - Diagnostics report\n"
        "  clear             - Clear ERROR state\n"
        "  quit              - Exit\n\n";
}
}  // namespace

int main() {
    printBanner();
    std::signal(SIGINT, signalHandler);

    wms::app::WashingMachineController controller;
    controller.initialize();
    printHelp();

    std::string line;
    while (g_running) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line.empty()) {
            continue;
        }

        if (line == "quit" || line == "exit") {
            break;
        } else if (line == "help") {
            printHelp();
        } else if (line == "status") {
            std::cout << controller.diagnosticsReport() << '\n';
        } else if (line == "demo") {
            controller.startCycle(wms::utils::CycleType::Normal);
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(90);
            while (g_running && std::chrono::steady_clock::now() < deadline) {
                const auto st = controller.currentState();
                std::cout << "[Demo] " << wms::core::toString(st) << '\n';
                if (st == wms::core::WashingMachineStateId::Complete) {
                    std::this_thread::sleep_for(std::chrono::seconds(4));
                    break;
                }
                if (st == wms::core::WashingMachineStateId::Error) {
                    controller.clearFault();
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
            std::cout << controller.diagnosticsReport() << '\n';
        } else if (line == "ai-start") {
            controller.startCycleWithAi();
            const auto plan = controller.lastAiPlan();
            std::cout << "AI: " << plan.rationale << " (score " << plan.energyScore << ")\n";
        } else if (line == "stop") {
            controller.stopCycle();
        } else if (line == "clear") {
            controller.clearFault();
        } else if (line.rfind("start", 0) == 0) {
            std::string cycle = "normal";
            if (line.size() > 5) {
                cycle = line.substr(5);
                while (!cycle.empty() && cycle[0] == ' ') {
                    cycle.erase(0, 1);
                }
            }
            wms::utils::CycleType ct = wms::utils::CycleType::Normal;
            if (cycle == "quick") ct = wms::utils::CycleType::Quick;
            else if (cycle == "heavy") ct = wms::utils::CycleType::Heavy;
            else if (cycle == "delicate") ct = wms::utils::CycleType::Delicate;
            controller.startCycle(ct);
        } else {
            std::cout << "Unknown command. Type 'help'.\n";
        }
    }

    controller.shutdown();
    wms::utils::Logger::instance().info("Main", "Goodbye");
    return 0;
}
