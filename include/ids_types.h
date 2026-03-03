#pragma once

#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace IDS {

// Simple value wrapper
struct SimpleValue {
    std::string value;
};

// IDS Value (can be simpleValue or XSD type)
struct IDSValue {
    std::optional<SimpleValue> simpleValue;
};

// Entity type
struct Entity {
    IDSValue name;
    std::optional<IDSValue> predefinedType;
};

// Classification type
struct Classification {
    std::optional<IDSValue> value;
    IDSValue system;
    std::optional<std::string> uri;
    std::string cardinality = "required";
    std::optional<std::string> instructions;
};

// Part of type
struct PartOf {
    Entity entity;
    std::optional<std::string> relation;
    std::string cardinality = "required";
    std::optional<std::string> instructions;
};

// Attribute type
struct Attribute {
    IDSValue name;
    std::optional<IDSValue> value;
    std::string cardinality = "required";
    std::optional<std::string> dataType;
    std::optional<std::string> instructions;
};

// Property type
struct Property {
    IDSValue propertySet;
    IDSValue baseName;
    std::optional<IDSValue> value;
    std::optional<std::string> uri;
    std::optional<std::string> dataType;
    std::string cardinality = "required";
    std::optional<std::string> instructions;
};

// Material type
struct Material {
    std::optional<IDSValue> value;
    std::optional<std::string> uri;
    std::string cardinality = "required";
    std::optional<std::string> instructions;
};

// Applicability type
struct Applicability {
    std::optional<Entity> entity;
    std::vector<PartOf> partOf;
    std::vector<Classification> classifications;
    std::vector<Attribute> attributes;
    std::vector<Property> properties;
    std::vector<Material> materials;
    std::optional<int> minOccurs;
    std::optional<std::string> maxOccurs;
};

// Requirements type (requirement facets)
struct Requirement {
    // Can be one of these
    std::optional<Entity> entity;
    std::vector<PartOf> partOf;
    std::vector<Classification> classifications;
    std::vector<Attribute> attributes;
    std::vector<Property> properties;
    std::vector<Material> materials;
};

// Requirements section
struct Requirements {
    std::vector<Requirement> requirements;
    std::optional<std::string> description;
};

// Specification
struct Specification {
    std::string name;
    std::vector<std::string> ifcVersions;
    std::optional<std::string> identifier;
    std::optional<std::string> description;
    std::optional<std::string> instructions;
    Applicability applicability;
    std::optional<Requirements> requirements;
};

// Info section
struct Info {
    std::string title;
    std::optional<std::string> copyright;
    std::optional<std::string> version;
    std::optional<std::string> description;
    std::optional<std::string> author;
    std::optional<std::string> date;
    std::optional<std::string> purpose;
    std::optional<std::string> milestone;
};

// Root IDS document
struct IDSDocument {
    Info info;
    std::vector<Specification> specifications;
};

} // namespace IDS
