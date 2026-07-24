#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <mutex>
#include <chrono>
#include <ctime>
#include <memory>

namespace cpp_logger {

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    FATAL = 4
};

inline std::string log_level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

class Logger {
public:
    // Singleton-like access
    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    // Delete copy and move constructors/assignment
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    // Set minimum log level (messages below this level are ignored)
    void set_level(LogLevel level) {
        std::lock_guard<std::mutex> lock(mutex_);
        min_level_ = level;
    }

    // Set output file (if empty, only console output)
    void set_file(const std::string& filename) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (file_stream_.is_open()) {
            file_stream_.close();
        }
        if (!filename.empty()) {
            file_stream_.open(filename, std::ios::out | std::ios::app);
        }
    }

    // Log a message
    void log(LogLevel level, const std::string& message) {
        if (level < min_level_) {
            return;
        }

        std::lock_guard<std::mutex> lock(mutex_);
        std::stringstream ss;
        format_timestamp(ss);
        ss << " [" << log_level_to_string(level) << "] " << message << std::endl;

        std::string log_line = ss.str();

        // Output to console
        std::cout << log_line;
        std::cout.flush();

        // Output to file if open
        if (file_stream_.is_open()) {
            file_stream_ << log_line;
            file_stream_.flush();
        }
    }

    // Convenience methods
    void debug(const std::string& message) { log(LogLevel::DEBUG, message); }
    void info(const std::string& message) { log(LogLevel::INFO, message); }
    void warning(const std::string& message) { log(LogLevel::WARNING, message); }
    void error(const std::string& message) { log(LogLevel::ERROR, message); }
    void fatal(const std::string& message) { log(LogLevel::FATAL, message); }

private:
    Logger() : min_level_(LogLevel::INFO) {}
    ~Logger() {
        if (file_stream_.is_open()) {
            file_stream_.close();
        }
    }

    void format_timestamp(std::stringstream& ss) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ) % 1000;

        std::tm tm{};
        localtime_s(&tm, &time_t); // Windows
        // For Linux/Mac: localtime_r(&time_t, &tm);
        // Fallback:
        #ifdef _WIN32
        localtime_s(&tm, &time_t);
        #else
        localtime_r(&time_t, &tm);
        #endif

        ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%r')
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    }

    LogLevel min_level_;
    std::ofstream file_stream_;
    std::mutex mutex_;
};

// Macros for convenient logging
#define LOG_DEBUG(msg) cpp_logger::Logger::instance().debug(msg)
#define LOG_INFO(msg) cpp_logger::Logger::instance().info(msg)
#define LOG_WARNING(msg) cpp_logger::Logger::instance().warning(msg)
#define LOG_ERROR(msg) cpp_logger::Logger::instance().error(msg)
#define LOG_FATAL(msg) cpp_logger::Logger::instance().fatal(msg)

} // namespace cpp_logger

#endif // LOGGER_HPP