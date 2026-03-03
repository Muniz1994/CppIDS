#include "ids_writer.h"
#include "ids_logger.h"
#include <pugixml.hpp>
#include <stdexcept>
#include <filesystem>
#include <cstdlib>

using namespace pugi;

namespace IDS {

static std::string resolvePath(const std::string& pathStr) {
    if (pathStr.empty()) return pathStr;

    std::string p = pathStr;

    // Expand ~ to home directory
    if (p.size() >= 1 && p[0] == '~') {
        const char* home = std::getenv("HOME");
        if (home) {
            if (p.size() == 1) {
                p = std::string(home);
            } else if (p[1] == '/') {
                p = std::string(home) + p.substr(1);
            }
        }
    }

    try {
        return std::filesystem::absolute(std::filesystem::path(p)).string();
    } catch (...) {
        return p;
    }
}

void IDSWriter::writeIDSValue(xml_node& parent, const std::string& elementName, const IDSValue& value) {
    xml_node valueNode = parent.append_child(elementName.c_str());
    
    if (value.simpleValue) {
        xml_node simpleValueNode = valueNode.append_child("simpleValue");
        simpleValueNode.text().set(value.simpleValue->value.c_str());
    }
}

void IDSWriter::writeEntity(xml_node& parent, const Entity& entity) {
    xml_node entityNode = parent.append_child("entity");
    
    writeIDSValue(entityNode, "name", entity.name);
    
    if (entity.predefinedType) {
        writeIDSValue(entityNode, "predefinedType", *entity.predefinedType);
    }
}

void IDSWriter::writeClassification(xml_node& parent, const Classification& classification) {
    xml_node classNode = parent.append_child("classification");
    
    if (classification.value) {
        writeIDSValue(classNode, "value", *classification.value);
    }
    
    writeIDSValue(classNode, "system", classification.system);
    
    if (classification.uri) {
        classNode.append_attribute("uri").set_value(classification.uri->c_str());
    }
    
    if (classification.cardinality != "required") {
        classNode.append_attribute("cardinality").set_value(classification.cardinality.c_str());
    }
    
    if (classification.instructions) {
        classNode.append_attribute("instructions").set_value(classification.instructions->c_str());
    }
}

void IDSWriter::writePartOf(xml_node& parent, const PartOf& partOf) {
    xml_node partOfNode = parent.append_child("partOf");
    
    writeEntity(partOfNode, partOf.entity);
    
    if (partOf.relation) {
        partOfNode.append_attribute("relation").set_value(partOf.relation->c_str());
    }
    
    if (partOf.cardinality != "required") {
        partOfNode.append_attribute("cardinality").set_value(partOf.cardinality.c_str());
    }
    
    if (partOf.instructions) {
        partOfNode.append_attribute("instructions").set_value(partOf.instructions->c_str());
    }
}

void IDSWriter::writeAttribute(xml_node& parent, const Attribute& attribute) {
    xml_node attrNode = parent.append_child("attribute");
    
    writeIDSValue(attrNode, "name", attribute.name);
    
    if (attribute.value) {
        writeIDSValue(attrNode, "value", *attribute.value);
    }
    
    if (attribute.cardinality != "required") {
        attrNode.append_attribute("cardinality").set_value(attribute.cardinality.c_str());
    }
    
    if (attribute.dataType) {
        attrNode.append_attribute("dataType").set_value(attribute.dataType->c_str());
    }
    
    if (attribute.instructions) {
        attrNode.append_attribute("instructions").set_value(attribute.instructions->c_str());
    }
}

void IDSWriter::writeProperty(xml_node& parent, const Property& property) {
    xml_node propNode = parent.append_child("property");
    
    writeIDSValue(propNode, "propertySet", property.propertySet);
    writeIDSValue(propNode, "baseName", property.baseName);
    
    if (property.value) {
        writeIDSValue(propNode, "value", *property.value);
    }
    
    if (property.uri) {
        propNode.append_attribute("uri").set_value(property.uri->c_str());
    }
    
    if (property.dataType) {
        propNode.append_attribute("dataType").set_value(property.dataType->c_str());
    }
    
    if (property.cardinality != "required") {
        propNode.append_attribute("cardinality").set_value(property.cardinality.c_str());
    }
    
    if (property.instructions) {
        propNode.append_attribute("instructions").set_value(property.instructions->c_str());
    }
}

void IDSWriter::writeMaterial(xml_node& parent, const Material& material) {
    xml_node matNode = parent.append_child("material");
    
    if (material.value) {
        writeIDSValue(matNode, "value", *material.value);
    }
    
    if (material.uri) {
        matNode.append_attribute("uri").set_value(material.uri->c_str());
    }
    
    if (material.cardinality != "required") {
        matNode.append_attribute("cardinality").set_value(material.cardinality.c_str());
    }
    
    if (material.instructions) {
        matNode.append_attribute("instructions").set_value(material.instructions->c_str());
    }
}

void IDSWriter::writeApplicability(xml_node& parent, const Applicability& applicability) {
    xml_node appNode = parent.append_child("applicability");
    
    if (applicability.entity) {
        writeEntity(appNode, *applicability.entity);
    }
    
    for (const auto& partOf : applicability.partOf) {
        writePartOf(appNode, partOf);
    }
    
    for (const auto& classification : applicability.classifications) {
        writeClassification(appNode, classification);
    }
    
    for (const auto& attribute : applicability.attributes) {
        writeAttribute(appNode, attribute);
    }
    
    for (const auto& property : applicability.properties) {
        writeProperty(appNode, property);
    }
    
    for (const auto& material : applicability.materials) {
        writeMaterial(appNode, material);
    }
    
    if (applicability.minOccurs) {
        appNode.append_attribute("minOccurs").set_value(std::to_string(*applicability.minOccurs).c_str());
    }
    
    if (applicability.maxOccurs) {
        appNode.append_attribute("maxOccurs").set_value(applicability.maxOccurs->c_str());
    }
}

void IDSWriter::writeRequirements(xml_node& parent, const Requirements& requirements) {
    xml_node reqNode = parent.append_child("requirements");
    
    if (requirements.description) {
        reqNode.append_attribute("description").set_value(requirements.description->c_str());
    }
    
    for (const auto& req : requirements.requirements) {
        if (req.entity) {
            writeEntity(reqNode, *req.entity);
        }
        
        for (const auto& partOf : req.partOf) {
            writePartOf(reqNode, partOf);
        }
        
        for (const auto& classification : req.classifications) {
            writeClassification(reqNode, classification);
        }
        
        for (const auto& attribute : req.attributes) {
            writeAttribute(reqNode, attribute);
        }
        
        for (const auto& property : req.properties) {
            writeProperty(reqNode, property);
        }
        
        for (const auto& material : req.materials) {
            writeMaterial(reqNode, material);
        }
    }
}

void IDSWriter::writeSpecification(xml_node& parent, const Specification& specification) {
    xml_node specNode = parent.append_child("specification");
    
    specNode.append_attribute("name").set_value(specification.name.c_str());
    
    // Write IFC versions
    std::string ifcVersions;
    for (size_t i = 0; i < specification.ifcVersions.size(); ++i) {
        if (i > 0) ifcVersions += " ";
        ifcVersions += specification.ifcVersions[i];
    }
    specNode.append_attribute("ifcVersion").set_value(ifcVersions.c_str());
    
    if (specification.identifier) {
        specNode.append_attribute("identifier").set_value(specification.identifier->c_str());
    }
    
    if (specification.description) {
        specNode.append_attribute("description").set_value(specification.description->c_str());
    }
    
    if (specification.instructions) {
        specNode.append_attribute("instructions").set_value(specification.instructions->c_str());
    }
    
    writeApplicability(specNode, specification.applicability);
    
    if (specification.requirements) {
        writeRequirements(specNode, *specification.requirements);
    }
}

void IDSWriter::writeInfo(xml_node& parent, const Info& info) {
    xml_node infoNode = parent.append_child("info");
    
    xml_node titleNode = infoNode.append_child("title");
    titleNode.text().set(info.title.c_str());
    
    if (info.copyright) {
        xml_node copyrightNode = infoNode.append_child("copyright");
        copyrightNode.text().set(info.copyright->c_str());
    }
    
    if (info.version) {
        xml_node versionNode = infoNode.append_child("version");
        versionNode.text().set(info.version->c_str());
    }
    
    if (info.description) {
        xml_node descriptionNode = infoNode.append_child("description");
        descriptionNode.text().set(info.description->c_str());
    }
    
    if (info.author) {
        xml_node authorNode = infoNode.append_child("author");
        authorNode.text().set(info.author->c_str());
    }
    
    if (info.date) {
        xml_node dateNode = infoNode.append_child("date");
        dateNode.text().set(info.date->c_str());
    }
    
    if (info.purpose) {
        xml_node purposeNode = infoNode.append_child("purpose");
        purposeNode.text().set(info.purpose->c_str());
    }
    
    if (info.milestone) {
        xml_node milestoneNode = infoNode.append_child("milestone");
        milestoneNode.text().set(info.milestone->c_str());
    }
}

void IDSWriter::write(const std::string& filePath, const IDSDocument& document) {
    std::string resolved = resolvePath(filePath);
    LoggerGuard guard("Writer", "Writing IDS file: " + resolved);
    
    xml_document doc;
    
    // Create root element with namespace
    xml_node root = doc.append_child("ids");
    root.append_attribute("xmlns").set_value("http://standards.buildingsmart.org/IDS");
    
    // Add namespace declaration for xsi
    xml_attribute xsiAttr = root.append_attribute("xmlns:xsi");
    xsiAttr.set_value("http://www.w3.org/2001/XMLSchema-instance");
    
    // Add schemaLocation
    xml_attribute schemaLocAttr = root.append_attribute("xsi:schemaLocation");
    schemaLocAttr.set_value("http://standards.buildingsmart.org/IDS http://standards.buildingsmart.org/IDS/1.0/ids.xsd");
    
    IDSLogger::debug("Writer", "Root element created with namespaces");
    
    // Write info
    IDSLogger::debug("Writer", "Writing info section - Title: " + document.info.title);
    writeInfo(root, document.info);
    IDSLogger::debug("Writer", "Info section written");
    
    // Write specifications
    if (!document.specifications.empty()) {
        xml_node specificationsNode = root.append_child("specifications");
        IDSLogger::debug("Writer", "Writing " + std::to_string(document.specifications.size()) + " specifications");
        
        for (size_t i = 0; i < document.specifications.size(); ++i) {
            try {
                const auto& spec = document.specifications[i];
                writeSpecification(specificationsNode, spec);
                IDSLogger::debug("Writer", "  Specification written: " + spec.name);
            } catch (const std::exception& e) {
                std::string error = "Failed to write specification " + std::to_string(i) + ": " + e.what();
                IDSLogger::error("Writer", error);
                throw;
            }
        }
        IDSLogger::info("Writer", "All specifications written successfully");
    }
    
    // Ensure output directory exists (create if necessary)
    std::filesystem::path dirPath = std::filesystem::path(resolved).parent_path();
    if (!dirPath.empty() && !std::filesystem::exists(dirPath)) {
        try {
            std::filesystem::create_directories(dirPath);
            IDSLogger::debug("Writer", "Created output directory: " + dirPath.string());
        } catch (const std::exception& e) {
            std::string error = "Failed to create output directory " + dirPath.string() + ": " + e.what();
            IDSLogger::error("Writer", error);
            throw std::runtime_error(error);
        }
    }
    
    // Save to file with formatted output
    if (!doc.save_file(resolved.c_str())) {
        std::string error = "Failed to write IDS file: " + resolved;
        IDSLogger::error("Writer", error);
        throw std::runtime_error(error);
    }
    
    IDSLogger::info("Writer", "File successfully written (" + 
        std::to_string(std::filesystem::file_size(resolved)) + " bytes)");
}

} // namespace IDS
