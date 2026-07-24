# cpp-logger

A simple, header-only C++ logging library with support for multiple log levels, thread safety, and file output.

## Features

- **Header-only**: Just include `logger.hpp`
- **Multiple Log Levels**: DEBUG, INFO, WARNING, ERROR, FATAL
- **Thread Safe**: Uses mutex to protect concurrent access
- **Flexible Output**: Log to console, file, or both
- **Timestamped**: Each log entry includes precise timestamp with milliseconds
- **Configurable Log Level**: Set minimum level to filter messages
- **Easy to Use**: Simple macros for logging

## Usage

### Basic Setup

```cpp
#include "logger.hpp"

int main() {
    // Set minimum log level (optional, defaults to INFO)
    cpp_logger::Logger::instance().set_level(cpp_logger::LogLevel::DEBUG);
    
    // Set log file (optional, empty means console only)
    cpp_logger::Logger::instance().set_file("app.log");
    
    // Log messages
    LOG_INFO("Application started");
    LOG_DEBUG("Debug information");
    LOG_WARNING("Warning message");
    LOG_ERROR("Error occurred");
    LOG_FATAL("Fatal error");
    
    return 0;
}
```

### Using Macros

The library provides convenient macros:

```cpp
LOG_DEBUG("This is a debug message");
LOG_INFO("This is an info message");
LOG_WARNING("This is a warning message");
LOG_ERROR("This is an error message");
LOG_FATAL("This is a fatal message");
```

### Log Levels

- `DEBUG`: Detailed diagnostic information
- `INFO`: General operational information
- `WARNING`: Potentially harmful situations
- `ERROR`: Error events
- `FATAL`: Severe errors causing premature termination

### Configuration Methods

- `set_level(LogLevel level)`: Set minimum log level to log
- `set_file(const std::string& filename)`: Set output file (empty string disables file logging)
- `log(LogLevel level, const std::string& message)`: Log a message directly

## Building

Since this is header-only, you only need to include `logger.hpp` in your project. However, if you want to build the example:

```bash
mkdir build
cd build
cmake ..
make
./cpp-logger-example
```

## Requirements

- C++11 or later
- Standard library only (no external dependencies)

## License

MIT License - see [LICENSE](LICENSE) file

## Example Output

Console output:
```
[2026-07-24 10:30:45.123] [INFO] Application started
[2026-07-24 10:30:45.124] [DEBUG] Debug information
[2026-07-24 10:30:45.125] [WARNING] Warning message
[2026-07-24 10:30:45.126] [ERROR] Error occurred
[2026-07-24 10:30:45.127] [FATAL] Fatal error
```

File output (`app.log`) will contain the same formatted lines.