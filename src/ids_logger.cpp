#include "ids_logger.h"
#include <iostream>
#include <iomanip>
#include <chrono>

namespace IDS {

// Singleton instance
static std::unique_ptr<IDSLogger> loggerInstance = nullptr;

IDSLogger::IDSLogger()
    : minLogLevel(LogLevel::INFO), 
      consoleOutputEnabled(true),
      showTimestampEnabled(true) {
}

IDSLogger& IDSLogger::getInstance() {
    if (!loggerInstance) {
        loggerInstance = std::unique_ptr<IDSLogger>(new IDSLogger());
    }
    return *loggerInstance;
}

void IDSLogger::setLogLevel(LogLevel level) {
    getInstance().minLogLevel = level;
}

void IDSLogger::setConsoleOutput(bool enabled) {
    getInstance().consoleOutputEnabled = enabled;
}

void IDSLogger::setShowTimestamp(bool enabled) {
    getInstance().showTimestampEnabled = enabled;
}

void IDSLogger::debug(const std::string& section, const std::string& message) {
    getInstance().logMessage(LogLevel::DEBUG, section, message);
}

void IDSLogger::info(const std::string& section, const std::string& message) {
    getInstance().logMessage(LogLevel::INFO, section, message);
}

void IDSLogger::warning(const std::string& section, const std::string& message) {
    getInstance().logMessage(LogLevel::WARNING, section, message);
}

void IDSLogger::error(const std::string& section, const std::string& message) {
    getInstance().logMessage(LogLevel::ERROR, section, message);
}

void IDSLogger::critical(const std::string& section, const std::string& message) {
    getInstance().logMessage(LogLevel::CRITICAL, section, message);
}

void IDSLogger::log(LogLevel level, const std::string& section, const std::string& message) {
    getInstance().logMessage(level, section, message);
}

std::string IDSLogger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARNING:
            return "WARNING";
        case LogLevel::ERROR:
            return "ERROR";
        case LogLevel::CRITICAL:
            return "CRITICAL";
        default:
            return "UNKNOWN";
    }
}

void IDSLogger::logMessage(LogLevel level, const std::string& section, const std::string& message) {
    if (level < minLogLevel) {
        return;
    }

    if (!consoleOutputEnabled) {
        return;
    }

    std::string formatted = formatMessage(level, section, message);
    
    // Use appropriate stream based on log level
    if (level >= LogLevel::WARNING) {
        std::cerr << formatted << std::endl;
    } else {
        std::cout << formatted << std::endl;
    }
}

std::string IDSLogger::formatMessage(LogLevel level, const std::string& section, const std::string& message) {
    std::ostringstream oss;
    
    // Add timestamp if enabled
    if (showTimestampEnabled) {
        oss << "[" << getTimestamp() << "] ";
    }
    
    // Add log level with color codes for terminal
    std::string levelStr = levelToString(level);
    oss << "[" << std::setw(8) << std::left << levelStr << "] ";
    
    // Add section
    if (!section.empty()) {
        oss << "[" << std::setw(15) << std::left << section << "] ";
    }
    
    // Add message
    oss << message;
    
    return oss.str();
}

std::string IDSLogger::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
        << "." << std::setfill('0') << std::setw(3) << ms.count();
    
    return oss.str();
}

LoggerGuard::LoggerGuard(const std::string& section, const std::string& operation)
    : section(section), operation(operation) {
    IDSLogger::debug(section, "→ Starting: " + operation);
}

LoggerGuard::~LoggerGuard() {
    IDSLogger::debug(section, "← Completed: " + operation);
}

} // namespace IDS
