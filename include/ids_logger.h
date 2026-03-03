#pragma once

#include <string>
#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <memory>

namespace IDS {

/**
 * @enum LogLevel
 * @brief Severity levels for logging
 */
enum class LogLevel {
    DEBUG = 0,      ///< Detailed debug information
    INFO = 1,       ///< General informational messages
    WARNING = 2,    ///< Warning messages
    ERROR = 3,      ///< Error messages
    CRITICAL = 4    ///< Critical failure messages
};

/**
 * @class IDSLogger
 * @brief Logging system for IDS reader and writer operations
 * 
 * Provides comprehensive logging with timestamps, log levels,
 * and formatted output for debugging file operations.
 */
class IDSLogger {
public:
    /**
     * Get the singleton instance of the logger
     * @return Reference to IDSLogger instance
     */
    static IDSLogger& getInstance();

    /**
     * Set the minimum log level to display
     * @param level Minimum LogLevel to display
     */
    static void setLogLevel(LogLevel level);

    /**
     * Enable or disable console output
     * @param enabled True to enable console output
     */
    static void setConsoleOutput(bool enabled);

    /**
     * Enable or disable timestamps in log messages
     * @param enabled True to enable timestamps
     */
    static void setShowTimestamp(bool enabled);

    /**
     * Log a debug message
     * @param section Section/component name
     * @param message Message to log
     */
    static void debug(const std::string& section, const std::string& message);

    /**
     * Log an info message
     * @param section Section/component name
     * @param message Message to log
     */
    static void info(const std::string& section, const std::string& message);

    /**
     * Log a warning message
     * @param section Section/component name
     * @param message Message to log
     */
    static void warning(const std::string& section, const std::string& message);

    /**
     * Log an error message
     * @param section Section/component name
     * @param message Message to log
     */
    static void error(const std::string& section, const std::string& message);

    /**
     * Log a critical message
     * @param section Section/component name
     * @param message Message to log
     */
    static void critical(const std::string& section, const std::string& message);

    /**
     * Log a message with specific level
     * @param level Log level
     * @param section Section/component name
     * @param message Message to log
     */
    static void log(LogLevel level, const std::string& section, const std::string& message);

    /**
     * Get the string representation of a log level
     * @param level Log level
     * @return String representation
     */
    static std::string levelToString(LogLevel level);


    IDSLogger();
    ~IDSLogger() = default;

    // Prevent copying
    IDSLogger(const IDSLogger&) = delete;
    IDSLogger& operator=(const IDSLogger&) = delete;
private:
    void logMessage(LogLevel level, const std::string& section, const std::string& message);
    std::string formatMessage(LogLevel level, const std::string& section, const std::string& message);
    std::string getTimestamp() const;

    LogLevel minLogLevel;
    bool consoleOutputEnabled;
    bool showTimestampEnabled;
};

/**
 * @class LoggerGuard
 * @brief RAII helper for logging operation scope
 * 
 * Automatically logs when entering and exiting a scope
 */
class LoggerGuard {
public:
    /**
     * Create a logger guard
     * @param section Section/component name
     * @param operation Operation description
     */
    LoggerGuard(const std::string& section, const std::string& operation);
    
    ~LoggerGuard();

private:
    std::string section;
    std::string operation;
};

} // namespace IDS
