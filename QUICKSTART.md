# CppIDS Quick Start Guide

## Building the Project

### Step 1: Navigate to the project directory
```bash
cd /home/brunom/Documents/Github/CppIDS
```

### Step 2: Create a build directory
```bash
mkdir -p build && cd build
```

### Step 3: Configure with CMake
```bash
cmake ..
```

The build system will automatically download and compile `pugixml` if it's not already installed on your system.

### Step 4: Build the project
```bash
cmake --build .
```

Or using make directly:
```bash
make
```

## Running the Test Program

After building, run the test program from the build directory:

```bash
./CppIDS
```

### What the test program does:

1. **Reads** the test IDS file: `test-files/IDS_requesitos_ifc_.ids`
2. **Parses** the XML structure into C++ objects
3. **Displays** information about the document structure:
   - Document title and version
   - All specifications with their names
   - Applicability information (which IFC entities)
   - Requirements (attributes, properties, classifications)
4. **Writes** the parsed document to: `test-files/IDS_output.ids`
5. **Verifies** the written file by reading it back

### Expected Output:

```
=== IDS Reader and Writer Test ===

Reading IDS file: test-files/IDS_requesitos_ifc_.ids

=== IDS DOCUMENT ===
Title: IDS_requesitos_ifc_
Version: 1.0

=== SPECIFICATIONS ===
Total Specifications: 2

[1] Coordenadas
    IFC Versions: IFC4, IFC4X3_ADD2
    Applicability:
      Entity: IFCMAPCONVERSION
      Min Occurs: 1
      Max Occurs: unbounded
    Requirements:
      - Attribute: Eastings [required]
      - Attribute: Northings [required]
      - Attribute: OrthogonalHeight [required]
      - Attribute: Scale = 1 [required]

[2] Sistema
    IFC Versions: IFC4, IFC4X3_ADD2
    Applicability:
      Entity: IFCPROJECTEDCRS
      Min Occurs: 1
      Max Occurs: unbounded
    Requirements:
      - Attribute: MapProjection = Transversa de Mercator [required]
      - Attribute: VerticalDatum = Cascais Helmert 1938 [required]
      - Attribute: MapZone = 06 [required]
      - Attribute: MapUnit = Metros [required]
      - Attribute: Name = PT-TM06/ETRS89: EPSG=3763 [required]

Writing IDS file: test-files/IDS_output.ids

Successfully wrote IDS file!

Verifying written file by reading it back...
Verification: Read 2 specifications from the written file.

=== Test Complete ===
```

## Using the Library in Your Code

### Basic Reading Example

```cpp
#include "include/ids_reader.h"
#include <iostream>

int main() {
    try {
        // Read an IDS file
        IDS::IDSDocument doc = IDS::IDSReader::read("myfile.ids");
        
        // Access the document
        std::cout << "Title: " << doc.info.title << std::endl;
        
        // Iterate through specifications
        for (const auto& spec : doc.specifications) {
            std::cout << "Spec: " << spec.name << std::endl;
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
```

### Basic Writing Example

```cpp
#include "include/ids_writer.h"
#include <iostream>

int main() {
    try {
        // Create a new document
        IDS::IDSDocument doc;
        doc.info.title = "My IDS";
        doc.info.version = "1.0";
        
        // Create a specification
        IDS::Specification spec;
        spec.name = "MySpecification";
        spec.ifcVersions = {"IFC4"};
        
        // Set up applicability
        IDS::Entity entity;
        IDS::SimpleValue name;
        name.value = "IFCWALL";
        entity.name.simpleValue = name;
        spec.applicability.entity = entity;
        
        // Add to document
        doc.specifications.push_back(spec);
        
        // Write to file
        IDS::IDSWriter::write("output.ids", doc);
        std::cout << "File written successfully!" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
```

## Project Structure

```
CppIDS/
├── CMakeLists.txt              # Build configuration
├── ids.xsd                     # IDS schema definition
├── main.cpp                    # Test program
├── README.md                   # Full documentation
├── QUICKSTART.md              # This file
├── examples.hpp               # Code examples
├── include/
│   ├── ids_types.h            # Data structure definitions
│   ├── ids_reader.h           # Reader class interface
│   └── ids_writer.h           # Writer class interface
├── src/
│   ├── ids_reader.cpp         # Reader implementation
│   └── ids_writer.cpp         # Writer implementation
├── test-files/
│   └── IDS_requesitos_ifc_.ids # Example IDS file
└── build/
    └── CppIDS                 # Compiled executable
```

## Common Tasks

### Reading and Modifying an IDS File

```cpp
// Read
auto doc = IDS::IDSReader::read("input.ids");

// Modify
doc.info.description = "Updated description";
for (auto& spec : doc.specifications) {
    // Modify specifications...
}

// Write back
IDS::IDSWriter::write("output.ids", doc);
```

### Creating an IDS File from Scratch

See `examples.hpp` for detailed examples of creating complex IDS documents programmatically.

### Accessing Nested Elements

```cpp
if (doc.specifications.size() > 0) {
    const auto& spec = doc.specifications[0];
    
    // Applicability entity
    if (spec.applicability.entity) {
        if (spec.applicability.entity->name.simpleValue) {
            std::string entityName = spec.applicability.entity->name.simpleValue->value;
        }
    }
    
    // Requirements
    if (spec.requirements) {
        for (const auto& req : spec.requirements->requirements) {
            // Process attributes, properties, classifications, etc.
        }
    }
}
```

## Troubleshooting

### CMake fails to find pugixml
The build system will automatically fetch pugixml v1.13 from GitHub. If you have network issues, you can pre-install pugixml using your package manager:

**Ubuntu/Debian:**
```bash
sudo apt-get install libpugixml-dev
```

**macOS:**
```bash
brew install pugixml
```

### File not found error
Make sure you run the executable from the correct directory:

```bash
cd /home/brunom/Documents/Github/CppIDS
./build/CppIDS
```

### XML parsing errors
Ensure your IDS file is valid XML and conforms to the IDS schema. You can validate against the provided `ids.xsd` file using tools like xmllint:

```bash
xmllint --schema ids.xsd test-files/IDS_requesitos_ifc_.ids
```

## Next Steps

- Review `README.md` for detailed API documentation
- Check `examples.hpp` for more code examples
- Examine the test program in `main.cpp`
- Look at `test-files/IDS_requesitos_ifc_.ids` for an example IDS file structure
- Visit https://github.com/buildingSMART/IDS for more information about the IDS standard
