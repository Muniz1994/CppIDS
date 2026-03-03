#include <iostream>
#include <iomanip>
#include "include/ids_reader.h"
#include "include/ids_writer.h"
#include "include/ids_logger.h"

void printIDSDocument(const IDS::IDSDocument& doc) {
    std::cout << "\n=== IDS DOCUMENT ===" << std::endl;
    std::cout << "Title: " << doc.info.title << std::endl;
    
    if (doc.info.version) {
        std::cout << "Version: " << *doc.info.version << std::endl;
    }
    if (doc.info.description) {
        std::cout << "Description: " << *doc.info.description << std::endl;
    }
    
    std::cout << "\n=== SPECIFICATIONS ===" << std::endl;
    std::cout << "Total Specifications: " << doc.specifications.size() << std::endl;
    
    for (size_t i = 0; i < doc.specifications.size(); ++i) {
        const auto& spec = doc.specifications[i];
        std::cout << "\n[" << (i + 1) << "] " << spec.name << std::endl;
        
        std::cout << "    IFC Versions: ";
        for (size_t j = 0; j < spec.ifcVersions.size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << spec.ifcVersions[j];
        }
        std::cout << std::endl;
        
        // Applicability
        std::cout << "    Applicability:" << std::endl;
        if (spec.applicability.entity) {
            if (spec.applicability.entity->name.simpleValue) {
                std::cout << "      Entity: " << spec.applicability.entity->name.simpleValue->value << std::endl;
            }
        }
        
        if (spec.applicability.minOccurs) {
            std::cout << "      Min Occurs: " << *spec.applicability.minOccurs << std::endl;
        }
        if (spec.applicability.maxOccurs) {
            std::cout << "      Max Occurs: " << *spec.applicability.maxOccurs << std::endl;
        }
        
        // Requirements
        if (spec.requirements) {
            std::cout << "    Requirements:" << std::endl;
            
            for (const auto& req : spec.requirements->requirements) {
                if (!req.attributes.empty()) {
                    for (const auto& attr : req.attributes) {
                        if (attr.name.simpleValue) {
                            std::cout << "      - Attribute: " << attr.name.simpleValue->value;
                            if (attr.value && attr.value->simpleValue) {
                                std::cout << " = " << attr.value->simpleValue->value;
                            }
                            std::cout << " [" << attr.cardinality << "]" << std::endl;
                        }
                    }
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    try {
        // Configure logging
        IDS::IDSLogger::setLogLevel(IDS::LogLevel::DEBUG);
        IDS::IDSLogger::setConsoleOutput(true);
        IDS::IDSLogger::setShowTimestamp(true);
        
        std::cout << "=== IDS Reader and Writer Test with Enhanced Logging ===" << std::endl;
        
        // Read the test IDS file
        std::string inputPath = (argc > 1) ? argv[1] : "../test-files/IDS_requesitos_ifc_.ids";
        std::cout << "\nReading IDS file: " << inputPath << std::endl;
        std::cout << std::string(80, '-') << std::endl;
        
        IDS::IDSDocument document = IDS::IDSReader::read(inputPath);
        
        std::cout << std::string(80, '-') << std::endl;
        
        // Print the parsed document
        printIDSDocument(document);
        
        // Write it back to a new file
        std::string outputPath = "../test-files/IDS_output.ids";
        std::cout << "\n\nWriting IDS file: " << outputPath << std::endl;
        std::cout << std::string(80, '-') << std::endl;
        
        IDS::IDSWriter::write(outputPath, document);
        
        std::cout << std::string(80, '-') << std::endl;
        std::cout << "Successfully wrote IDS file!" << std::endl;
        
        // Read the written file to verify
        std::cout << "\n\nVerifying written file by reading it back..." << std::endl;
        std::cout << std::string(80, '-') << std::endl;
        
        IDS::IDSDocument verifyDocument = IDS::IDSReader::read(outputPath);
        
        std::cout << std::string(80, '-') << std::endl;
        std::cout << "Verification: Read " << verifyDocument.specifications.size() 
                  << " specifications from the written file." << std::endl;
        
        std::cout << "\n=== Test Complete ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}