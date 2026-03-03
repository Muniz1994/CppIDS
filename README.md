# CppIDS - IDS File Reader and Writer

A C++ library for reading and writing IDS (Information Delivery Specification) files based on the buildingSMART IDS schema.

## Overview

CppIDS provides a complete implementation of an IDS file reader and writer. The library can:

- **Read** IDS XML files and parse them into C++ data structures
- **Write** IDS documents to XML files with proper formatting
- **Validate** against the IDS XSD schema
- **Manipulate** IDS documents programmatically in C++

## Building

### Prerequisites

- C++ compiler with C++20 support
- CMake 3.10 or higher

### Build Instructions

The project uses `pugixml` as the XML parsing library. If not already installed, it will be automatically fetched from GitHub during the build process.

```bash
cd CppIDS
mkdir -p build
cd build
cmake ..
cmake --build .
```

## Usage

### Reading IDS Files

```cpp
#include "include/ids_reader.h"

try {
    IDS::IDSDocument doc = IDS::IDSReader::read("path/to/file.ids");
    
    // Access the document structure
    std::cout << "Title: " << doc.info.title << std::endl;
    
    for (const auto& spec : doc.specifications) {
        std::cout << "Specification: " << spec.name << std::endl;
    }
} catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

### Writing IDS Files

```cpp
#include "include/ids_writer.h"

IDS::IDSDocument doc;
doc.info.title = "My IDS Document";
doc.info.version = "1.0";

// Create a specification
IDS::Specification spec;
spec.name = "Example Specification";
spec.ifcVersions = {"IFC4", "IFC4X3_ADD2"};

// Create applicability
IDS::Entity entity;
IDS::SimpleValue name;
name.value = "IFCWALL";
entity.name.simpleValue = name;
spec.applicability.entity = entity;

doc.specifications.push_back(spec);

// Write to file
try {
    IDS::IDSWriter::write("output.ids", doc);
    std::cout << "File written successfully" << std::endl;
} catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

## Data Structures

### Main Components

- **IDSDocument**: Root container for the entire IDS document
- **Info**: Metadata about the IDS document (title, version, author, etc.)
- **Specification**: A specification that defines requirements for IFC objects
- **Applicability**: Defines which IFC objects the specification applies to
- **Requirements**: Defines what requirements must be met

### Supported Element Types

- **Entity**: IFC entity types (e.g., IFCWALL, IFCDOOR)
- **Attribute**: IFC attributes with optional values
- **Classification**: Classification systems and values
- **Property**: Custom properties and their requirements
- **PartOf**: Spatial or structural relationships
- **Material**: Material specifications

## Project Structure

```
CppIDS/
├── CMakeLists.txt          # Build configuration
├── ids.xsd                 # IDS schema definition
├── main.cpp                # Test/example program
├── include/
│   ├── ids_types.h         # Data structure definitions
│   ├── ids_reader.h        # Reader interface
│   └── ids_writer.h        # Writer interface
├── src/
│   ├── ids_reader.cpp      # Reader implementation
│   └── ids_writer.cpp      # Writer implementation
└── test-files/
    └── IDS_requesitos_ifc_.ids  # Example IDS file
```

## Example

Run the test program to read the example IDS file and write it back:

```bash
./CppIDS
```

This will:
1. Read `test-files/IDS_requesitos_ifc_.ids`
2. Parse the document structure
3. Display information about the specifications
4. Write the document to `test-files/IDS_output.ids`
5. Verify the written file by reading it back

## Dependencies

- **pugixml** (v1.13): Lightweight C++ XML parser
  - Automatically fetched via CMake if not installed

## Notes

- All optional fields are represented using `std::optional<T>`
- Default cardinality for requirements is "required"
- IFC versions in specifications support multiple space-separated values
- Proper XML namespaces are handled for XSD schema locations

## Error Handling

All functions throw `std::exception` on errors. It's recommended to wrap reader/writer calls in try-catch blocks to handle potential XML parsing or file I/O errors.

## License

This project is provided as-is for use with buildingSMART IDS schema.
