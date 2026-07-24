#include "logger.hpp"

int main() {
    // Configure logger
    cpp_logger::Logger::instance().set_level(cpp_logger::LogLevel::DEBUG);
    cpp_logger::Logger::instance().set_file("application.log");

    // Log messages at different levels
    LOG_DEBUG("This is a debug message");
    LOG_INFO("This is an info message");
    LOG_WARNING("This is a warning message");
    LOG_ERROR("This is an error message");
    LOG_FATAL("This is a fatal message");

    // Example with formatted message
    int value = 42;
    LOG_INFO("The answer is: " + std::to_string(value));

    return 0;
}