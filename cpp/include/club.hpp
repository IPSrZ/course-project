#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string_view>
#include <vector>

#include "base_equipment.hpp"

namespace cyberclub {

// The club fund: the club OWNS its units (vector of unique_ptr).
// LR6: two Find overloads — search by title and by inventory number.
class Club final {
public:
    Club() = default;
    Club(const Club&) = delete;
    Club& operator=(const Club&) = delete;

    void Add(std::unique_ptr<BaseEquipment> unit);

    // LR6: same NAME, different PARAMETER lists. The compiler picks the
    // version by the argument types at COMPILE time; the return type
    // does not take part in the choice.
    [[nodiscard]] BaseEquipment* Find(std::string_view title);
    [[nodiscard]] BaseEquipment* Find(int inventoryNumber);

    [[nodiscard]] std::size_t Count() const;

    // Prints the fund: through BaseEquipment& operator<< prints the REAL
    // type of every unit (the virtual Describe inside).
    void PrintFund(std::ostream& os) const;

private:
    std::vector<std::unique_ptr<BaseEquipment>> m_units;
};

}  // namespace cyberclub
