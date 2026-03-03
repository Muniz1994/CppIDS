#include "ids_reader.h"
#include "ids_logger.h"
#include <pugixml.hpp>
#include <stdexcept>
#include <filesystem>
#include <cstdlib>

using namespace pugi;

namespace IDS {

    namespace fs = std::filesystem;

    std::string resolvePath(const std::string& inputPath) {
        try {
            fs::path p(inputPath);

            // weakly_canonical creates an absolute path and resolves ".", "..", and symlinks.
            // Unlike canonical(), it does NOT throw an error if the file doesn't exist yet.
            fs::path resolved = fs::weakly_canonical(p);

            // Return as a standard string.
            // Note: On Windows this uses '\'. If you want '/' everywhere, use resolved.generic_string()
            return resolved.string();

        } catch (const fs::filesystem_error& e) {
            std::cerr << "Filesystem error: " << e.what() << '\n';
            return "";
        }
    }

IDSValue IDSReader::parseIDSValue(const xml_node& node) {
    IDSValue value;
    
    // Try to find simpleValue element
    xml_node simpleValueNode = node.child("simpleValue");
    if (!simpleValueNode.empty()) {
        SimpleValue sv;
        sv.value = simpleValueNode.text().as_string();
        value.simpleValue = sv;
    }
    
    return value;
}

Entity IDSReader::parseEntity(const xml_node& node) {
    Entity entity;
    
    xml_node nameNode = node.child("name");
    if (!nameNode.empty()) {
        entity.name = parseIDSValue(nameNode);
    }
    
    xml_node predefinedTypeNode = node.child("predefinedType");
    if (!predefinedTypeNode.empty()) {
        entity.predefinedType = parseIDSValue(predefinedTypeNode);
    }
    
    return entity;
}

Classification IDSReader::parseClassification(const xml_node& node) {
    Classification classification;
    
    xml_node valueNode = node.child("value");
    if (!valueNode.empty()) {
        classification.value = parseIDSValue(valueNode);
    }
    
    xml_node systemNode = node.child("system");
    if (!systemNode.empty()) {
        classification.system = parseIDSValue(systemNode);
    }
    
    const char* uri = node.attribute("uri").value();
    if (uri && uri[0] != '\0') {
        classification.uri = uri;
    }
    
    const char* cardinality = node.attribute("cardinality").value();
    if (cardinality && cardinality[0] != '\0') {
        classification.cardinality = cardinality;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        classification.instructions = instructions;
    }
    
    return classification;
}

PartOf IDSReader::parsePartOf(const xml_node& node) {
    PartOf partOf;
    
    xml_node entityNode = node.child("entity");
    if (!entityNode.empty()) {
        partOf.entity = parseEntity(entityNode);
    }
    
    const char* relation = node.attribute("relation").value();
    if (relation && relation[0] != '\0') {
        partOf.relation = relation;
    }
    
    const char* cardinality = node.attribute("cardinality").value();
    if (cardinality && cardinality[0] != '\0') {
        partOf.cardinality = cardinality;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        partOf.instructions = instructions;
    }
    
    return partOf;
}

Attribute IDSReader::parseAttribute(const xml_node& node) {
    Attribute attribute;
    
    xml_node nameNode = node.child("name");
    if (!nameNode.empty()) {
        attribute.name = parseIDSValue(nameNode);
    }
    
    xml_node valueNode = node.child("value");
    if (!valueNode.empty()) {
        attribute.value = parseIDSValue(valueNode);
    }
    
    const char* cardinality = node.attribute("cardinality").value();
    if (cardinality && cardinality[0] != '\0') {
        attribute.cardinality = cardinality;
    }
    
    const char* dataType = node.attribute("dataType").value();
    if (dataType && dataType[0] != '\0') {
        attribute.dataType = dataType;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        attribute.instructions = instructions;
    }
    
    return attribute;
}

Property IDSReader::parseProperty(const xml_node& node) {
    Property property;
    
    xml_node propertySetNode = node.child("propertySet");
    if (!propertySetNode.empty()) {
        property.propertySet = parseIDSValue(propertySetNode);
    }
    
    xml_node baseNameNode = node.child("baseName");
    if (!baseNameNode.empty()) {
        property.baseName = parseIDSValue(baseNameNode);
    }
    
    xml_node valueNode = node.child("value");
    if (!valueNode.empty()) {
        property.value = parseIDSValue(valueNode);
    }
    
    const char* uri = node.attribute("uri").value();
    if (uri && uri[0] != '\0') {
        property.uri = uri;
    }
    
    const char* dataType = node.attribute("dataType").value();
    if (dataType && dataType[0] != '\0') {
        property.dataType = dataType;
    }
    
    const char* cardinality = node.attribute("cardinality").value();
    if (cardinality && cardinality[0] != '\0') {
        property.cardinality = cardinality;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        property.instructions = instructions;
    }
    
    return property;
}

Material IDSReader::parseMaterial(const xml_node& node) {
    Material material;
    
    xml_node valueNode = node.child("value");
    if (!valueNode.empty()) {
        material.value = parseIDSValue(valueNode);
    }
    
    const char* uri = node.attribute("uri").value();
    if (uri && uri[0] != '\0') {
        material.uri = uri;
    }
    
    const char* cardinality = node.attribute("cardinality").value();
    if (cardinality && cardinality[0] != '\0') {
        material.cardinality = cardinality;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        material.instructions = instructions;
    }
    
    return material;
}

Applicability IDSReader::parseApplicability(const xml_node& node) {
    Applicability applicability;
    
    xml_node entityNode = node.child("entity");
    if (!entityNode.empty()) {
        applicability.entity = parseEntity(entityNode);
    }
    
    for (xml_node partOfNode = node.child("partOf"); !partOfNode.empty(); partOfNode = partOfNode.next_sibling("partOf")) {
        applicability.partOf.push_back(parsePartOf(partOfNode));
    }
    
    for (xml_node classNode = node.child("classification"); !classNode.empty(); classNode = classNode.next_sibling("classification")) {
        applicability.classifications.push_back(parseClassification(classNode));
    }
    
    for (xml_node attrNode = node.child("attribute"); !attrNode.empty(); attrNode = attrNode.next_sibling("attribute")) {
        applicability.attributes.push_back(parseAttribute(attrNode));
    }
    
    for (xml_node propNode = node.child("property"); !propNode.empty(); propNode = propNode.next_sibling("property")) {
        applicability.properties.push_back(parseProperty(propNode));
    }
    
    for (xml_node matNode = node.child("material"); !matNode.empty(); matNode = matNode.next_sibling("material")) {
        applicability.materials.push_back(parseMaterial(matNode));
    }
    
    const char* minOccurs = node.attribute("minOccurs").value();
    if (minOccurs && minOccurs[0] != '\0') {
        applicability.minOccurs = std::stoi(minOccurs);
    }
    
    const char* maxOccurs = node.attribute("maxOccurs").value();
    if (maxOccurs && maxOccurs[0] != '\0') {
        applicability.maxOccurs = maxOccurs;
    }
    
    return applicability;
}

Requirements IDSReader::parseRequirements(const xml_node& node) {
    Requirements requirements;
    
    const char* description = node.attribute("description").value();
    if (description && description[0] != '\0') {
        requirements.description = description;
    }
    
    // Parse various requirement types
    for (xml_node child = node.first_child(); !child.empty(); child = child.next_sibling()) {
        Requirement req;
        std::string childName = child.name();
        
        if (childName == "entity") {
            req.entity = parseEntity(child);
        } else if (childName == "partOf") {
            req.partOf.push_back(parsePartOf(child));
        } else if (childName == "classification") {
            req.classifications.push_back(parseClassification(child));
        } else if (childName == "attribute") {
            req.attributes.push_back(parseAttribute(child));
        } else if (childName == "property") {
            req.properties.push_back(parseProperty(child));
        } else if (childName == "material") {
            req.materials.push_back(parseMaterial(child));
        }
        
        requirements.requirements.push_back(req);
    }
    
    return requirements;
}

Specification IDSReader::parseSpecification(const xml_node& node) {
    Specification spec;
    
    spec.name = node.attribute("name").as_string();
    IDSLogger::debug("Reader", "Parsing specification: " + spec.name);
    
    // Parse IFC versions
    std::string ifcVersionStr = node.attribute("ifcVersion").as_string();
    if (!ifcVersionStr.empty()) {
        size_t pos = 0;
        while ((pos = ifcVersionStr.find(' ')) != std::string::npos) {
            spec.ifcVersions.push_back(ifcVersionStr.substr(0, pos));
            ifcVersionStr.erase(0, pos + 1);
        }
        if (!ifcVersionStr.empty()) {
            spec.ifcVersions.push_back(ifcVersionStr);
        }
        IDSLogger::debug("Reader", "  IFC Versions: " + std::to_string(spec.ifcVersions.size()));
    } else {
        IDSLogger::warning("Reader", "  No IFC versions specified for: " + spec.name);
    }
    
    const char* identifier = node.attribute("identifier").value();
    if (identifier && identifier[0] != '\0') {
        spec.identifier = identifier;
    }
    
    const char* description = node.attribute("description").value();
    if (description && description[0] != '\0') {
        spec.description = description;
    }
    
    const char* instructions = node.attribute("instructions").value();
    if (instructions && instructions[0] != '\0') {
        spec.instructions = instructions;
    }
    
    // Parse applicability
    xml_node applicabilityNode = node.child("applicability");
    if (!applicabilityNode.empty()) {
        spec.applicability = parseApplicability(applicabilityNode);
        IDSLogger::debug("Reader", "  Applicability parsed");
    } else {
        IDSLogger::warning("Reader", "  No applicability section found for: " + spec.name);
    }
    
    // Parse requirements
    xml_node requirementsNode = node.child("requirements");
    if (!requirementsNode.empty()) {
        spec.requirements = parseRequirements(requirementsNode);
        int reqCount = spec.requirements->requirements.size();
        IDSLogger::debug("Reader", "  Requirements parsed: " + std::to_string(reqCount));
    }
    
    return spec;
}

Info IDSReader::parseInfo(const xml_node& node) {
    Info info;
    
    xml_node titleNode = node.child("title");
    info.title = titleNode.text().as_string();
    
    xml_node copyrightNode = node.child("copyright");
    if (!copyrightNode.empty()) {
        info.copyright = copyrightNode.text().as_string();
    }
    
    xml_node versionNode = node.child("version");
    if (!versionNode.empty()) {
        info.version = versionNode.text().as_string();
    }
    
    xml_node descriptionNode = node.child("description");
    if (!descriptionNode.empty()) {
        info.description = descriptionNode.text().as_string();
    }
    
    xml_node authorNode = node.child("author");
    if (!authorNode.empty()) {
        info.author = authorNode.text().as_string();
    }
    
    xml_node dateNode = node.child("date");
    if (!dateNode.empty()) {
        info.date = dateNode.text().as_string();
    }
    
    xml_node purposeNode = node.child("purpose");
    if (!purposeNode.empty()) {
        info.purpose = purposeNode.text().as_string();
    }
    
    xml_node milestoneNode = node.child("milestone");
    if (!milestoneNode.empty()) {
        info.milestone = milestoneNode.text().as_string();
    }
    
    return info;
}

IDSDocument IDSReader::read(const std::string& filePath) {
    std::string resolved = resolvePath(filePath);
    LoggerGuard guard("Reader", "Reading IDS file: " + resolved);

    // Check if file exists
    if (!std::filesystem::exists(resolved)) {
        std::string error = "File does not exist: " + resolved;
        IDSLogger::error("Reader", error);
        throw std::runtime_error(error);
    }

    IDSLogger::debug("Reader", "File exists, file size: " + 
        std::to_string(std::filesystem::file_size(resolved)) + " bytes");

    xml_document doc;
    xml_parse_result result = doc.load_file(resolved.c_str());
    
    if (!result) {
        std::string error = "XML parsing failed at offset " + 
            std::to_string(result.offset) + ": " + result.description();
        IDSLogger::error("Reader", error);
        throw std::runtime_error("Failed to parse IDS file: " + error);
    }
    
    IDSLogger::info("Reader", "XML file successfully parsed");
    
    IDSDocument idsDoc;
    
    // Find root element
    xml_node idsRoot = doc.child("ids");
    if (idsRoot.empty()) {
        std::string error = "No root 'ids' element found in the document";
        IDSLogger::error("Reader", error);
        throw std::runtime_error(error);
    }
    
    IDSLogger::debug("Reader", "Root element found: 'ids'");
    
    // Parse info
    xml_node infoNode = idsRoot.child("info");
    if (!infoNode.empty()) {
        IDSLogger::debug("Reader", "Parsing info section...");
        idsDoc.info = parseInfo(infoNode);
        IDSLogger::info("Reader", "Info section parsed - Title: " + idsDoc.info.title);
    } else {
        IDSLogger::warning("Reader", "No info section found");
    }
    
    // Parse specifications
    xml_node specificationsNode = idsRoot.child("specifications");
    if (!specificationsNode.empty()) {
        int specCount = 0;
        for (xml_node specNode = specificationsNode.child("specification"); 
             !specNode.empty(); 
             specNode = specNode.next_sibling("specification")) {
            try {
                idsDoc.specifications.push_back(parseSpecification(specNode));
                specCount++;
            } catch (const std::exception& e) {
                IDSLogger::warning("Reader", "Failed to parse specification: " + 
                    std::string(e.what()));
            }
        }
        IDSLogger::info("Reader", "Parsed " + std::to_string(specCount) + " specifications");
    } else {
        IDSLogger::warning("Reader", "No specifications section found");
    }
    
    IDSLogger::info("Reader", "IDS document reading completed successfully");
    return idsDoc;
}

} // namespace IDS
