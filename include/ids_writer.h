#pragma once

#include "ids_types.h"
#include <string>
#include <pugixml.hpp>

namespace IDS {

class IDSWriter {
public:
    /**
     * Write an IDSDocument to an XML file
     * @param filePath Path where the IDS file will be saved
     * @param document The IDSDocument to write
     */
    static void write(const std::string& filePath, const IDSDocument& document);

private:
    // Helper functions for writing various elements
    static void writeIDSValue(pugi::xml_node& parent, const std::string& elementName, const IDSValue& value);
    static void writeEntity(pugi::xml_node& parent, const Entity& entity);
    static void writeClassification(pugi::xml_node& parent, const Classification& classification);
    static void writePartOf(pugi::xml_node& parent, const PartOf& partOf);
    static void writeAttribute(pugi::xml_node& parent, const Attribute& attribute);
    static void writeProperty(pugi::xml_node& parent, const Property& property);
    static void writeMaterial(pugi::xml_node& parent, const Material& material);
    static void writeApplicability(pugi::xml_node& parent, const Applicability& applicability);
    static void writeRequirements(pugi::xml_node& parent, const Requirements& requirements);
    static void writeSpecification(pugi::xml_node& parent, const Specification& specification);
    static void writeInfo(pugi::xml_node& parent, const Info& info);
};

} // namespace IDS
