#pragma once

#include "utils/ThreadSafeQueue.hpp"

#include <atomic>
#include <fstream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>

namespace wms::utils {

enum class LogLevel : std::uint8_t {
    Trace = 0,
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

struct LogRecord {
    LogLevel level;
    std::string component;
    std::string message;
    std::string timestamp;
};

/// Production-grade thread-safe logger with async worker and file sink.
class Logger {
public:
    static Logger& instance();

    void setLevel(LogLevel level);
    void enableFileSink(const std::string& path);
    void disableFileSink();
    void startAsyncWorker();
    void stopAsyncWorker();

    void log(LogLevel level, const std::string& component, const std::string& message);

    template <typename... Args>
    void trace(const std::string& component, Args&&... args) {
        log(LogLevel::Trace, component, format(std::forward<Args>(args)...));
    }
    template <typename... Args>
    void debug(const std::string& component, Args&&... args) {
        log(LogLevel::Debug, component, format(std::forward<Args>(args)...));
    }
    template <typename... Args>
    void info(const std::string& component, Args&&... args) {
        log(LogLevel::Info, component, format(std::forward<Args>(args)...));
    }
    template <typename... Args>
    void warning(const std::string& component, Args&&... args) {
        log(LogLevel::Warning, component, format(std::forward<Args>(args)...));
    }
    template <typename... Args>
    void error(const std::string& component, Args&&... args) {
        log(LogLevel::Error, component, format(std::forward<Args>(args)...));
    }
    template <typename... Args>
    void critical(const std::string& component, Args&&... args) {
        log(LogLevel::Critical, component, format(std::forward<Args>(args)...));
    }

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    template <typename T>
    static std::string format(T&& value) {
        std::ostringstream oss;
        oss << std::forward<T>(value);
        return oss.str();
    }
    template <typename T, typename... Rest>
    static std::string format(T&& first, Rest&&... rest) {
        std::ostringstream oss;
        oss << std::forward<T>(first);
        ((oss << ' ' << std::forward<Rest>(rest)), ...);
        return oss.str();
    }

    void workerLoop();
    void writeRecord(const LogRecord& record);

    static const char* levelToString(LogLevel level);
    static std::string timestamp();

    mutable std::mutex configMutex_;
    LogLevel minLevel_{LogLevel::Info};
    std::unique_ptr<std::ofstream> fileSink_;

    ThreadSafeQueue<LogRecord> queue_;
    std::thread worker_;
    std::atomic<bool> workerRunning_{false};
};

}  // namespace wms::utils
