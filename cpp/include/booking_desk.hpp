#pragma once

#include <concepts>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

#include "base_equipment.hpp"
#include "bookable.hpp"

namespace cyberclub {

// LR6: concept for the class template — T must be a unit of the LR4
// hierarchy (an heir of the abstract BaseEquipment).
template <typename T>
concept EquipmentUnit = std::derived_from<T, BaseEquipment>;

// LR6: second concept — T additionally implements the LR5 booking contract.
// An heir of the interface IBookable.
template <typename T>
concept BookableUnit = std::derived_from<T, IBookable>;

// LR6: template CLASS of the admin desk — a card of one unit of a concrete
// type. The constraint std::derived_from is verified at compile time:
// BookingDesk<std::string> simply does not exist as a type.
// The whole template lives in the header, as required by the assignment.
template <EquipmentUnit T>
class BookingDesk final {
public:
    // The desk OWNS its unit: unique_ptr, no new/delete anywhere.
    explicit BookingDesk(std::unique_ptr<T> unit)
        : m_unit{ std::move(unit) } {}

    // Copying a desk is meaningless: one desk — one unit.
    BookingDesk(const BookingDesk&) = delete;
    BookingDesk& operator=(const BookingDesk&) = delete;

    // Non-template method. The choice between the branches is made at
    // COMPILE time: for GamingPC/GameConsole (BookableUnit) the booking
    // compiles in, for ArcadeMachine — only the refusal branch. Compare
    // with the LR5 dynamic_cast demo, which asked the object at RUNTIME.
    void TryBook(std::string_view visitor) {
        if constexpr (BookableUnit<T>) {
            m_unit->BookFor(visitor);  // T has the IBookable part
        } else {
            std::cout << "  [desk] " << m_unit->Title()
                      << ": booking is not supported — on-site play only\n";
        }
    }

    [[nodiscard]] int ChargeFor(int minutes) const {
        return m_unit->ChargeFor(minutes);  // delegates to the stored unit
    }

    [[nodiscard]] std::string Card() const {
        return m_unit->Describe();  // virtual: prints the REAL type
    }

    [[nodiscard]] const T& unit() const {
        return *m_unit;
    }

    // LR6: template METHOD — its own template parameter U besides the
    // class parameter T. U may be a DIFFERENT unit type.
    template <EquipmentUnit U>
    [[nodiscard]] bool RateIsLowerThan(const U& other) const {
        return m_unit->HourlyRate() < other.HourlyRate();
    }

private:
    std::unique_ptr<T> m_unit;
};

}  // namespace cyberclub
