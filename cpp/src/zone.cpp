#include "zone.hpp"

#include "base_equipment.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

Zone::Zone(std::string code)
    : m_code{ std::move(code) } {
    std::cout << "[ctor] Zone created: " << m_code << "\n";
}

// Copy ctor: used by deep copy of BaseEquipment — the copy gets its own zone.
Zone::Zone(const Zone& other)
    : m_code{ other.m_code } {
    std::cout << "[ctor] Zone copy: " << m_code << "\n";
}

Zone::~Zone() {
    std::cout << "[dtor] Zone destroyed: " << m_code << "\n";
}

void Zone::RenameCode(std::string_view code) {
    std::cout << "  [zone] " << m_code << " renamed to " << code << "\n";
    m_code = std::string(code);
}

void Zone::Report(const BaseEquipment& item) const {
    std::cout << "  [zone " << m_code << "] got report: " << item.Describe() << "\n";
}

[[nodiscard]] const std::string& Zone::code() const {
    return m_code;
}

}  // namespace cyberclub
