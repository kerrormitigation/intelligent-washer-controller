#include "utils/Logger.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>

namespace wms::utils {

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

Logger::Logger() = default;

Logger::~Logger() {
    stopAsyncWorker();
}

void Logger::setLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(configMutex_);
    minLevel_ = level;
}

void Logger::enableFileSink(const std::string& path) {
    std::lock_guard<std::mutex> lock(configMutex_);
    fileSink_ = std::make_unique<std::ofstream>(path, std::ios::app);
}

void Logger::disableFileSink() {
    std::lock_guard<std::mutex> lock(configMutex_);
    fileSink_.reset();
}

void Logger::startAsyncWorker() {
    if (workerRunning_) {
        return;
    }
    workerRunning_ = true;
    worker_ = std::thread([this] { workerLoop(); });
}

void Logger::stopAsyncWorker() {
    if (!workerRunning_) {
        return;
    }
    workerRunning_ = false;
    queue_.push(LogRecord{LogLevel::Trace, "", "", ""});  // wake
    if (worker_.joinable()) {
        worker_.join();
    }
}

void Logger::log(LogLevel level, const std::string& component, const std::string& message) {
    LogRecord rec{level, component, message, timestamp()};
    if (workerRunning_) {
        queue_.push(std::move(rec));
    } else {
        writeRecord(rec);
    }
}

void Logger::workerLoop() {
    while (workerRunning_) {
        if (auto rec = queue_.waitPop(200)) {
            if (!rec->component.empty() || !rec->message.empty()) {
                writeRecord(*rec);
            }
        }
    }
    while (auto rec = queue_.tryPop()) {
        writeRecord(*rec);
    }
}

void Logger::writeRecord(const LogRecord& record) {
    std::lock_guard<std::mutex> lock(configMutex_);
    if (record.level < minLevel_) {
        return;
    }
    const std::string line = "[" + record.timestamp + "] [" + levelToString(record.level) +
                             "] [" + record.component + "] " + record.message;
    std::cout << line << std::endl;
    if (fileSink_ && fileSink_->is_open()) {
        *fileSink_ << line << std::endl;
        fileSink_->flush();
    }
}

const char* Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info: return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Critical: return "CRIT";
        default: return "UNKNOWN";
    }
}

std::string Logger::timestamp() {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                        now.time_since_epoch()) %
                    1000;
    std::ostringstream oss;
#ifdef _WIN32
    std::tm tm_buf{};
    localtime_s(&tm_buf, &time);
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
#else
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
#endif
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

}  // namespace wms::utils
