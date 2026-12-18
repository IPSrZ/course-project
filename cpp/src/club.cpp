#include "club.hpp"

#include "bookable.hpp"
#include "club_exceptions.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <utility>

namespace cyberclub {

Club::Club() {
    // Default behavior: a lambda written right in the field (LR7).
    m_onWaitingAdded = [](std::string_view guest) {
        std::cout << "  [notify] " << guest << " added to the waiting list\n";
    };
}

void Club::Add(std::unique_ptr<BaseEquipment> unit) {
    m_units.push_back(std::move(unit));  // ownership moves into the vector
}

const BaseEquipment* Club::Find(std::string_view title) const {
    // LR7: the manual loop of LR6 became the std::find_if algorithm;
    // the search rule is passed in as a LAMBDA.
    const auto found = std::ranges::find_if(m_units, [title](const auto& unit) {
        return unit->Title() == title;
    });
    return found != m_units.end() ? found->get() : nullptr;
}

const BaseEquipment* Club::Find(int inventoryNumber) const {
    const auto found = std::ranges::find_if(m_units, [inventoryNumber](const auto& unit) {
        return unit->InventoryNumber() == inventoryNumber;
    });
    return found != m_units.end() ? found->get() : nullptr;
}

std::size_t Club::Count() const {
    return m_units.size();
}

void Club::PrintFund(std::ostream& os) const {
    for (const auto& unit : m_units) {
        os << "  " << *unit << "\n";  // BaseEquipment& -> operator<< -> virtual Describe
    }
}

bool Club::Book(std::string_view title, std::string_view visitor) {
    // Find the REAL element of the vector (Find gives out a const pointer,
    // and here the club works with its own storage).
    const auto found = std::ranges::find_if(m_units, [title](const auto& unit) {
        return unit->Title() == title;
    });
    if (found == m_units.end()) {
        return false;
    }
    auto* bookable = dynamic_cast<IBookable*>(found->get());  // does the unit book at all?
    if (bookable == nullptr) {
        std::cout << "  [club] " << title << ": booking is not supported — on-site play only\n";
        return false;
    }
    try {
        bookable->BookFor(visitor);  // the domain rule throws when busy
        return true;
    } catch (const AlreadyBookedError&) {
        AddToWaitingList(std::string{visitor});  // the club knows what to do
        return false;
    }
}

void Club::SortByTitle() {
    // ranges::sort with a PROJECTION: the comparison rule is a lambda.
    std::ranges::sort(m_units, {}, [](const auto& unit) {
        return unit->Title();
    });
}

const BaseEquipment* Club::Cheapest() const {
    if (m_units.empty()) {
        return nullptr;
    }
    const auto cheapest = std::ranges::min_element(m_units, {}, [](const auto& unit) {
        return unit->HourlyRate();
    });
    return cheapest->get();
}

const BaseEquipment* Club::MostExpensive() const {
    if (m_units.empty()) {
        return nullptr;
    }
    const auto priciest = std::ranges::max_element(m_units, {}, [](const auto& unit) {
        return unit->HourlyRate();
    });
    return priciest->get();
}

bool Club::HasBookedUnits() const {
    // std::any_of: is there at least one booked unit?
    return std::ranges::any_of(m_units, [](const auto& unit) {
        const auto* bookable = dynamic_cast<const IBookable*>(unit.get());
        return bookable != nullptr && bookable->IsBooked();
    });
}

std::vector<std::string> Club::BookedUnitCards() const {
    // views::transform turns each unique_ptr into a raw pointer (a view —
    // nothing is copied yet), then std::copy_if picks the booked units...
    const auto pointers = m_units | std::views::transform([](const auto& unit) {
        return unit.get();
    });
    std::vector<const BaseEquipment*> booked;
    std::copy_if(pointers.begin(), pointers.end(), std::back_inserter(booked),
                 [](const BaseEquipment* unit) {
                     const auto* bookable = dynamic_cast<const IBookable*>(unit);
                     return bookable != nullptr && bookable->IsBooked();
                 });
    // ...then std::transform: each unit -> its description string.
    std::vector<std::string> cards;
    cards.reserve(booked.size());
    std::transform(booked.begin(), booked.end(), std::back_inserter(cards),
                   [](const BaseEquipment* unit) { return unit->Describe(); });
    return cards;
}

bool Club::RemoveByTitle(std::string_view title) {
    // std::erase_if (C++20): removes AND erases in one call; the unique_ptr
    // of each removed element destroys the unit itself.
    const auto removed = std::erase_if(m_units, [title](const auto& unit) {
        return unit->Title() == title;
    });
    return removed > 0;
}

Money Club::TotalForDurations(const BaseEquipment& unit, std::span<const int> durations) const {
    // std::span: the club receives a VIEW of someone else's array
    // (std::array or std::vector) and copies nothing.
    return std::accumulate(durations.begin(), durations.end(), Money{},
                           [&unit](Money sum, const int minutes) {
                               return sum + Money::OfRubles(unit.ChargeFor(minutes));
                           });
}

std::span<const std::unique_ptr<BaseEquipment>> Club::Fund() const {
    return m_units;  // implicit conversion: vector -> span (no copy)
}

void Club::AddToWaitingList(std::string guest) {
    m_waitingList.push_back(guest);  // to the tail: fast on std::list
    if (m_onWaitingAdded) {
        m_onWaitingAdded(guest);  // call the behavior stored in the field
    }
}

std::string Club::ServeNextWaitingGuest() {
    if (m_waitingList.empty()) {
        return {};
    }
    // LR7 RULE: a reference to a container element must not outlive the
    // container change — so COPY the front element BEFORE pop_front.
    const std::string guest = m_waitingList.front();
    m_waitingList.pop_front();  // from the head: fast on std::list
    return guest;
}

std::size_t Club::WaitingCount() const {
    return m_waitingList.size();
}

const std::list<std::string>& Club::WaitingList() const {
    return m_waitingList;
}

void Club::AddRevenue(std::string_view zone, Money amount) {
    m_revenueByZone[std::string{zone}] += amount;  // map keeps keys sorted
}

const std::map<std::string, Money>& Club::Revenue() const {
    return m_revenueByZone;
}

Money Club::TotalRevenue() const {
    // accumulate over map VALUES: the lambda folds Money with Money.
    return std::accumulate(m_revenueByZone.begin(), m_revenueByZone.end(), Money{},
                           [](Money sum, const auto& pair) { return sum + pair.second; });
}

std::function<bool(std::string_view)> Club::TitleMatcher() const {
    // LR7: [this] capture — the lambda carries a pointer to THIS club and
    // uses its private m_units through the Find method.
    return [this](std::string_view title) { return Find(title) != nullptr; };
}

void Club::SetWaitingListHook(std::function<void(std::string_view)> hook) {
    m_onWaitingAdded = std::move(hook);  // behavior replaced at RUNTIME
}

}  // namespace cyberclub
