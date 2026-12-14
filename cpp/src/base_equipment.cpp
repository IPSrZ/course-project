#include "base_equipment.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

// Protected default ctor: title and zone are unknown yet.
BaseEquipment::BaseEquipment()
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_title{ "unnamed" } {
    std::cout << "[ctor] BaseEquipment() default: inv#" << m_inventoryNumber << "\n";
}

BaseEquipment::BaseEquipment(std::string_view title, std::shared_ptr<Zone> zone)
    : m_inventoryNumber{ NextInventoryNumber() }  // static counter: unique number
    , m_title{ title }
    , m_zone{ std::move(zone) } {
    std::cout << "[ctor] BaseEquipment: inv#" << m_inventoryNumber << " " << m_title << "\n";
}

// virtual dtor: deleting a heir through a base pointer (unique_ptr<BaseEquipment>)
// runs the full destruction chain. Without virtual it would be undefined behavior.
BaseEquipment::~BaseEquipment() {
    if (m_title.empty()) {  // moved-from object: an empty shell
        std::cout << "[dtor] ~BaseEquipment: (moved-out)\n";
        return;
    }
    std::cout << "[dtor] ~BaseEquipment: inv#" << m_inventoryNumber << " " << m_title << "\n";
}

// Deep copy ctor: the copy gets its own Zone, not the original's one.
BaseEquipment::BaseEquipment(const BaseEquipment& other)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_title{ other.m_title }
    , m_zone{ other.m_zone ? std::make_shared<Zone>(*other.m_zone) : nullptr } {
    std::cout << "[ctor] BaseEquipment(copy): inv#" << m_inventoryNumber << " " << m_title << "\n";
}

// Move ctor: the zone handle and the identity (inventory number) are taken
// from the source, not copied. The source becomes an empty shell.
BaseEquipment::BaseEquipment(BaseEquipment&& other) noexcept
    : m_inventoryNumber{ other.m_inventoryNumber }
    , m_title{ std::move(other.m_title) }
    , m_zone{ std::move(other.m_zone) } {
    other.m_inventoryNumber = 0;
    std::cout << "[ctor] BaseEquipment(move): inv#" << m_inventoryNumber << "\n";
}

BaseEquipment& BaseEquipment::operator=(const BaseEquipment& other) {
    if (this == &other) {  // self-assignment must not break the object
        std::cout << "  [assign] self-assignment ignored\n";
        return *this;
    }
    m_title = other.m_title;
    m_zone = other.m_zone ? std::make_shared<Zone>(*other.m_zone) : nullptr;
    std::cout << "  [assign] copy: inv#" << m_inventoryNumber << " <- inv#" << other.m_inventoryNumber
              << "\n";
    return *this;  // enables a = b = c
}

BaseEquipment& BaseEquipment::operator=(BaseEquipment&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    m_title = std::move(other.m_title);
    m_zone = std::move(other.m_zone);  // the old zone of *this is released here
    m_inventoryNumber = other.m_inventoryNumber;
    other.m_inventoryNumber = 0;
    std::cout << "  [assign] move into inv#" << m_inventoryNumber << "\n";
    return *this;
}

std::string BaseEquipment::Describe() const {
    return Header() + ", rate " + std::to_string(HourlyRate()) + " rub/hour";
}

std::string_view BaseEquipment::Title() const {
    return m_title;
}

int BaseEquipment::InventoryNumber() const {
    return m_inventoryNumber;
}

void BaseEquipment::MoveToZone(std::shared_ptr<Zone> zone) {
    m_zone = std::move(zone);
}

void BaseEquipment::RenameZone(std::string_view code) {
    if (m_zone) {
        m_zone->RenameCode(code);
    }
}

void BaseEquipment::ReportToZone() const {
    if (m_zone) {
        m_zone->Report(*this);  // pass the current object to another object
    }
}

int BaseEquipment::NextInventoryNumber() {
    return ++m_lastNumber;
}

// String processing: normalize a serial number by dropping dashes.
std::string BaseEquipment::NormalizeSerial(std::string_view serial) {
    std::string result{};
    for (const char symbol : serial) {
        if (symbol != '-') {
            result += symbol;
        }
    }
    return result;
}

std::string BaseEquipment::Header() const {
    return m_title + " [zone " + (m_zone ? m_zone->code() : "-") + "]";
}

}  // namespace cyberclub
