#pragma once

#include "ids_types.h"
#include <string>
#include <memory>
#include <pugixml.hpp>

namespace IDS {

class IDSReader {
public:
    /**
     * Read and parse an IDS XML file
     * @param filePath Path to the IDS file
     * @return Parsed IDSDocument
     */
    static IDSDocument read(const std::string& filePath);

private:
    // Helper functions for parsing various elements
    static IDSValue parseIDSValue(const pugi::xml_node& node);
    static Entity parseEntity(const pugi::xml_node& node);
    static Classification parseClassification(const pugi::xml_node& node);
    static PartOf parsePartOf(const pugi::xml_node& node);
    static Attribute parseAttribute(const pugi::xml_node& node);
    static Property parseProperty(const pugi::xml_node& node);
    static Material parseMaterial(const pugi::xml_node& node);
    static Applicability parseApplicability(const pugi::xml_node& node);
    static Requirements parseRequirements(const pugi::xml_node& node);
    static Specification parseSpecification(const pugi::xml_node& node);
    static Info parseInfo(const pugi::xml_node& node);
};

} // namespace IDS
