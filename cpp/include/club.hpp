#pragma once

#include <cstddef>
#include <functional>
#include <iosfwd>
#include <list>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "base_equipment.hpp"
#include "money.hpp"

namespace cyberclub {

// LR7: the project storage moved to STANDARD containers. Each container is
// chosen for its access pattern:
// - std::vector  — the fund: frequent access by position, contiguous memory;
//   holds the base type AND heirs together (unique_ptr keeps the real type);
// - std::list    — the waiting list: fast add/remove at the ends;
// - std::map     — revenue per zone: keys kept sorted, fast lookup by key.
class Club final {
public:
    // LR7: behavior in a std::function field, set with a lambda in the ctor
    // and replaceable at runtime (SetWaitingListHook).
    Club();

    Club(const Club&) = delete;
    Club& operator=(const Club&) = delete;

    void Add(std::unique_ptr<BaseEquipment> unit);

    // LR6 overloads; LR7: the search loops became std::find_if.
    // const-only: the club gives out read-only access to its units.
    [[nodiscard]] const BaseEquipment* Find(std::string_view title) const;
    [[nodiscard]] const BaseEquipment* Find(int inventoryNumber) const;

    [[nodiscard]] std::size_t Count() const;
    void PrintFund(std::ostream& os) const;

    // Booking through the club: a busy unit sends the guest to the waiting
    // list (the domain rule throws, the club catches and reacts).
    bool Book(std::string_view title, std::string_view visitor);

    // --- LR7: algorithms over the fund --------------------------------------

    void SortByTitle();                      // ranges::sort + projection lambda
    [[nodiscard]] const BaseEquipment* Cheapest() const;        // min_element
    [[nodiscard]] const BaseEquipment* MostExpensive() const;   // max_element
    [[nodiscard]] bool HasBookedUnits() const;                  // any_of
    [[nodiscard]] std::vector<std::string> BookedUnitCards() const; // copy_if + transform
    [[nodiscard]] bool RemoveByTitle(std::string_view title);       // erase_if

    // std::span: a VIEW over durations — the club copies nothing.
    [[nodiscard]] Money TotalForDurations(const BaseEquipment& unit,
                                          std::span<const int> durations) const;

    // A read-only view over the fund, for pipelines in main().
    [[nodiscard]] std::span<const std::unique_ptr<BaseEquipment>> Fund() const;

    // --- LR7: waiting list (std::list) ----------------------------------------

    void AddToWaitingList(std::string guest);
    [[nodiscard]] std::string ServeNextWaitingGuest();
    [[nodiscard]] std::size_t WaitingCount() const;
    [[nodiscard]] const std::list<std::string>& WaitingList() const;

    // --- LR7: revenue per zone (std::map) --------------------------------------

    void AddRevenue(std::string_view zone, Money amount);
    [[nodiscard]] const std::map<std::string, Money>& Revenue() const;
    [[nodiscard]] Money TotalRevenue() const;

    // --- LR7: captures and behavior ---------------------------------------------

    // LR7: lambda capturing [this] — a matcher bound to THIS club.
    [[nodiscard]] std::function<bool(std::string_view)> TitleMatcher() const;

    // LR7: replaceable behavior — a lambda stored in a std::function field.
    void SetWaitingListHook(std::function<void(std::string_view)> hook);

private:
    std::vector<std::unique_ptr<BaseEquipment>> m_units;
    std::list<std::string> m_waitingList;
    std::map<std::string, Money> m_revenueByZone;
    std::function<void(std::string_view)> m_onWaitingAdded;
};

}  // namespace cyberclub
