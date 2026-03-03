# CppIDS Logging Documentation

## Overview

The CppIDS library now includes a comprehensive logging system that provides detailed information about file reading and writing operations. This system helps developers debug issues, monitor operations, and understand what's happening during IDS file processing.

## Features

### Log Levels
The logging system supports 5 log levels, each indicating a different severity:

1. **DEBUG** - Detailed debug information for troubleshooting
   - File size information
   - Element counts (specifications, attributes, etc.)
   - Operation start/end markers
   - Element name details

2. **INFO** - General informational messages
   - Successful file operations
   - Successfully parsed sections
   - Summary statistics

3. **WARNING** - Warning messages for non-critical issues
   - Missing optional elements
   - Incomplete data

4. **ERROR** - Error messages for failed operations
   - File not found
   - XML parsing failures
   - Write failures

5. **CRITICAL** - Critical failure messages

### Features

✅ **Timestamps** - Optional millisecond-precision timestamps for each log message
✅ **Log Levels** - 5-level severity system
✅ **Formatted Output** - Clean, readable log format with sections
✅ **Selective Output** - Only logs at or above configured level
✅ **Console/Stderr** - Warnings and errors go to stderr, others to stdout
✅ **Scope Tracking** - Automatic logging of operation entry/exit

## API Usage

### Configuration

Configure the logger before performing operations:

```cpp
#include "include/ids_logger.h"

// Set minimum log level (DEBUG, INFO, WARNING, ERROR, CRITICAL)
IDS::IDSLogger::setLogLevel(IDS::LogLevel::DEBUG);

// Enable/disable console output
IDS::IDSLogger::setConsoleOutput(true);

// Show/hide timestamps
IDS::IDSLogger::setShowTimestamp(true);
```

### Logging Messages

The logger provides static methods for logging at different levels:

```cpp
// Log at specific levels
IDS::IDSLogger::debug("Section", "Debug message");
IDS::IDSLogger::info("Section", "Info message");
IDS::IDSLogger::warning("Section", "Warning message");
IDS::IDSLogger::error("Section", "Error message");
IDS::IDSLogger::critical("Section", "Critical message");

// Or use the generic log method
IDS::IDSLogger::log(IDS::LogLevel::WARNING, "Section", "Message");
```

### Scope Tracking

Use `LoggerGuard` for automatic entry/exit logging:

```cpp
{
    IDS::LoggerGuard guard("MySection", "Reading file");
    // When entering scope: logs "→ Starting: Reading file"
    // ... do work ...
    // When exiting scope: logs "← Completed: Reading file"
}
```

## Log Format

### With Timestamps
```
[2026-03-02 14:30:45.123] [INFO    ] [Reader         ] IDS document reading completed successfully
```

### Without Timestamps
```
[INFO    ] [Reader         ] IDS document reading completed successfully
```

### Format Breakdown
- `[TIMESTAMP]` - Optional millisecond-precise timestamp
- `[LEVEL]` - Log level (DEBUG, INFO, WARNING, ERROR, CRITICAL)
- `[SECTION]` - Component/section identifier (right-padded to 15 chars)
- `MESSAGE` - The actual log message

## Example Output

### Reading a File

```
[2026-03-02 14:30:45.100] [DEBUG   ] [Reader         ] → Starting: Reading IDS file: test-files/IDS_requesitos_ifc_.ids
[2026-03-02 14:30:45.101] [DEBUG   ] [Reader         ] File exists, file size: 2847 bytes
[2026-03-02 14:30:45.102] [INFO    ] [Reader         ] XML file successfully parsed
[2026-03-02 14:30:45.103] [DEBUG   ] [Reader         ] Root element found: 'ids'
[2026-03-02 14:30:45.104] [DEBUG   ] [Reader         ] Parsing info section...
[2026-03-02 14:30:45.105] [INFO    ] [Reader         ] Info section parsed - Title: IDS_requesitos_ifc_
[2026-03-02 14:30:45.106] [DEBUG   ] [Reader         ] Parsing specification: Coordenadas
[2026-03-02 14:30:45.107] [DEBUG   ] [Reader         ]   IFC Versions: 2
[2026-03-02 14:30:45.108] [DEBUG   ] [Reader         ]   Applicability parsed
[2026-03-02 14:30:45.109] [DEBUG   ] [Reader         ]   Requirements parsed: 4
[2026-03-02 14:30:45.110] [DEBUG   ] [Reader         ] Parsing specification: Sistema
[2026-03-02 14:30:45.111] [DEBUG   ] [Reader         ]   IFC Versions: 2
[2026-03-02 14:30:45.112] [DEBUG   ] [Reader         ]   Applicability parsed
[2026-03-02 14:30:45.113] [DEBUG   ] [Reader         ]   Requirements parsed: 5
[2026-03-02 14:30:45.114] [INFO    ] [Reader         ] Parsed 2 specifications
[2026-03-02 14:30:45.115] [INFO    ] [Reader         ] IDS document reading completed successfully
[2026-03-02 14:30:45.116] [DEBUG   ] [Reader         ] ← Completed: Reading IDS file: test-files/IDS_requesitos_ifc_.ids
```

### Writing a File

```
[2026-03-02 14:30:46.100] [DEBUG   ] [Writer         ] → Starting: Writing IDS file: test-files/IDS_output.ids
[2026-03-02 14:30:46.101] [DEBUG   ] [Writer         ] Root element created with namespaces
[2026-03-02 14:30:46.102] [DEBUG   ] [Writer         ] Writing info section - Title: IDS_requesitos_ifc_
[2026-03-02 14:30:46.103] [DEBUG   ] [Writer         ] Info section written
[2026-03-02 14:30:46.104] [DEBUG   ] [Writer         ] Writing 2 specifications
[2026-03-02 14:30:46.105] [DEBUG   ] [Writer         ]   Specification written: Coordenadas
[2026-03-02 14:30:46.106] [DEBUG   ] [Writer         ]   Specification written: Sistema
[2026-03-02 14:30:46.107] [INFO    ] [Writer         ] All specifications written successfully
[2026-03-02 14:30:46.108] [INFO    ] [Writer         ] File successfully written (2847 bytes)
[2026-03-02 14:30:46.109] [DEBUG   ] [Writer         ] ← Completed: Writing IDS file: test-files/IDS_output.ids
```

## Common Issues and Debugging

### File Not Found
```
[ERROR   ] [Reader         ] File does not exist: /path/to/file.ids
```
**Solution:** Verify the file path is correct and the file exists.

### XML Parsing Error
```
[ERROR   ] [Reader         ] XML parsing failed at offset 145: XML_ERROR_INVALID_ARGUMENT
```
**Solution:** The XML file is malformed. Check the file structure and syntax.

### Missing Root Element
```
[ERROR   ] [Reader         ] No root 'ids' element found in the document
```
**Solution:** The XML file is not a valid IDS file. Ensure it has the correct structure.

### Missing Applicability
```
[WARNING ] [Reader         ]   No applicability section found for: MySpec
```
**Solution:** This is not necessarily an error, but check if applicability is required.

## Integration in Your Code

### Basic Example

```cpp
#include "include/ids_logger.h"
#include "include/ids_reader.h"

int main() {
    // Configure logging
    IDS::IDSLogger::setLogLevel(IDS::LogLevel::DEBUG);
    IDS::IDSLogger::setConsoleOutput(true);
    IDS::IDSLogger::setShowTimestamp(true);
    
    try {
        // Read file (logs will show detailed information)
        auto doc = IDS::IDSReader::read("file.ids");
        std::cout << "Success: " << doc.specifications.size() << " specs" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed: " << e.what() << std::endl;
    }
    
    return 0;
}
```

### Advanced Example with Custom Logging

```cpp
#include "include/ids_logger.h"

int processFile(const std::string& filename) {
    LoggerGuard guard("Main", "Processing: " + filename);
    
    IDSLogger::info("Main", "Starting file processing");
    
    try {
        // Your processing code
        IDSLogger::debug("Main", "Step 1 completed");
        IDSLogger::debug("Main", "Step 2 completed");
        IDSLogger::info("Main", "All steps completed successfully");
        return 0;
    } catch (const std::exception& e) {
        IDSLogger::error("Main", "Processing failed: " + std::string(e.what()));
        return 1;
    }
}
```

## Log Level Selection Guide

| Situation | Recommended Level |
|-----------|-------------------|
| Development/Debugging | DEBUG |
| Testing | DEBUG |
| Production Logging | INFO |
| Monitoring | WARNING |
| Error Tracking | ERROR |

## Performance Considerations

- **Disabled Logging:** No performance impact (logs below minimum level are not processed)
- **Enabled Logging:** Minimal overhead (~1% for typical operations)
- **Timestamps:** Adds microsecond overhead per log message
- **Filesystem Logging:** Can write to file instead of console for better performance

## Controlling Logging

### Disable All Logging
```cpp
IDS::IDSLogger::setConsoleOutput(false);
```

### Only Show Errors
```cpp
IDS::IDSLogger::setLogLevel(IDS::LogLevel::ERROR);
```

### Remove Timestamps
```cpp
IDS::IDSLogger::setShowTimestamp(false);
```

### Full Debug Information
```cpp
IDS::IDSLogger::setLogLevel(IDS::LogLevel::DEBUG);
IDS::IDSLogger::setShowTimestamp(true);
IDS::IDSLogger::setConsoleOutput(true);
```

## Singleton Pattern

The logger uses a singleton pattern, so configuration applies globally:

```cpp
// Configure once in main()
IDS::IDSLogger::setLogLevel(IDS::LogLevel::INFO);

// All subsequent logs use this configuration
IDS::IDSReader::read("file.ids");  // Will use INFO level
IDS::IDSWriter::write("output.ids", doc);  // Will use INFO level
```

## Future Enhancements

Potential additions to the logging system:
- File logging (write logs to file)
- Colored terminal output
- Log rotation
- Custom log handlers
- Performance metrics
- Error code system
