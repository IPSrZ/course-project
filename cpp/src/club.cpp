#include "club.hpp"

#include <ostream>
#include <utility>

namespace cyberclub {

void Club::Add(std::unique_ptr<BaseEquipment> unit) {
    m_units.push_back(std::move(unit));  // ownership moves into the vector
}

BaseEquipment* Club::Find(std::string_view title) {
    for (const auto& unit : m_units) {
        if (unit->Title() == title) {
            return unit.get();  // non-owning pointer: the vector keeps ownership
        }
    }
    return nullptr;  // "not found" is a normal result of a search, not an error
}

BaseEquipment* Club::Find(int inventoryNumber) {
    for (const auto& unit : m_units) {
        if (unit->InventoryNumber() == inventoryNumber) {
            return unit.get();
        }
    }
    return nullptr;
}

std::size_t Club::Count() const {
    return m_units.size();
}

void Club::PrintFund(std::ostream& os) const {
    for (const auto& unit : m_units) {
        os << "  " << *unit << "\n";  // BaseEquipment& -> operator<< -> virtual Describe
    }
}

}  // namespace cyberclub
