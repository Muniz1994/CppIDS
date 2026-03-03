#pragma once

/**
 * @example example_usage.cpp
 * 
 * This file demonstrates how to use the CppIDS library to:
 * 1. Read an existing IDS file
 * 2. Create a new IDS document programmatically
 * 3. Write the document to a file
 */

#include "include/ids_reader.h"
#include "include/ids_writer.h"
#include <iostream>

// Example 1: Read an existing IDS file
void example_read_ids() {
    try {
        IDS::IDSDocument doc = IDS::IDSReader::read("example.ids");
        
        std::cout << "Document Title: " << doc.info.title << std::endl;
        if (doc.info.version) {
            std::cout << "Version: " << *doc.info.version << std::endl;
        }
        
        std::cout << "Number of specifications: " << doc.specifications.size() << std::endl;
        
        for (const auto& spec : doc.specifications) {
            std::cout << "  - " << spec.name << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error reading IDS file: " << e.what() << std::endl;
    }
}

// Example 2: Create a new IDS document
void example_create_ids() {
    try {
        // Create document info
        IDS::IDSDocument doc;
        doc.info.title = "Wall Requirements";
        doc.info.version = "1.0";
        doc.info.description = "IDS for checking wall specifications";
        
        // Create a specification
        IDS::Specification wallSpec;
        wallSpec.name = "Wall Specification";
        wallSpec.ifcVersions = {"IFC4", "IFC4X3_ADD2"};
        wallSpec.description = "Requirements for wall objects";
        
        // Define applicability (which objects this spec applies to)
        IDS::Entity entity;
        IDS::SimpleValue entityName;
        entityName.value = "IFCWALL";
        entity.name.simpleValue = entityName;
        wallSpec.applicability.entity = entity;
        
        // Create requirements
        IDS::Requirements requirements;
        
        // Add an attribute requirement
        IDS::Requirement attrReq;
        IDS::Attribute nameAttr;
        IDS::SimpleValue attrName;
        attrName.value = "Name";
        nameAttr.name.simpleValue = attrName;
        nameAttr.cardinality = "required";
        attrReq.attributes.push_back(nameAttr);
        
        requirements.requirements.push_back(attrReq);
        wallSpec.requirements = requirements;
        
        // Add specification to document
        doc.specifications.push_back(wallSpec);
        
        // Write to file
        IDS::IDSWriter::write("new_ids.ids", doc);
        std::cout << "IDS file created successfully: new_ids.ids" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error creating IDS file: " << e.what() << std::endl;
    }
}

// Example 3: Modify and write an existing IDS file
void example_modify_ids() {
    try {
        // Read existing file
        IDS::IDSDocument doc = IDS::IDSReader::read("input.ids");
        
        // Modify info
        if (!doc.info.author) {
            doc.info.author = "John Doe";
        }
        
        // Add or modify specifications
        for (auto& spec : doc.specifications) {
            if (!spec.description) {
                spec.description = "Modified specification";
            }
        }
        
        // Write modified document
        IDS::IDSWriter::write("output.ids", doc);
        std::cout << "Modified IDS file saved: output.ids" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error modifying IDS file: " << e.what() << std::endl;
    }
}

// Example 4: Create a complex specification with multiple requirements
void example_complex_specification() {
    try {
        IDS::IDSDocument doc;
        doc.info.title = "Complex Building Requirements";
        doc.info.version = "2.0";
        
        IDS::Specification spec;
        spec.name = "Door and Window Specification";
        spec.ifcVersions = {"IFC4", "IFC4X3_ADD2"};
        
        // Applicability: both doors and windows
        IDS::Entity entity;
        IDS::SimpleValue entityName;
        entityName.value = "IFCDOOR|IFCWINDOW"; // Pattern-based matching
        entity.name.simpleValue = entityName;
        spec.applicability.entity = entity;
        spec.applicability.minOccurs = 1;
        spec.applicability.maxOccurs = "unbounded";
        
        // Requirements with multiple attributes
        IDS::Requirements requirements;
        
        // Requirement 1: Name attribute
        IDS::Requirement nameReq;
        IDS::Attribute nameAttr;
        IDS::SimpleValue name;
        name.value = "Name";
        nameAttr.name.simpleValue = name;
        nameAttr.cardinality = "required";
        nameReq.attributes.push_back(nameAttr);
        requirements.requirements.push_back(nameReq);
        
        // Requirement 2: Mark attribute
        IDS::Requirement markReq;
        IDS::Attribute markAttr;
        IDS::SimpleValue mark;
        mark.value = "Mark";
        markAttr.name.simpleValue = mark;
        markAttr.cardinality = "optional";
        markReq.attributes.push_back(markAttr);
        requirements.requirements.push_back(markReq);
        
        spec.requirements = requirements;
        doc.specifications.push_back(spec);
        
        // Write to file
        IDS::IDSWriter::write("complex_ids.ids", doc);
        std::cout << "Complex IDS file created: complex_ids.ids" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}
