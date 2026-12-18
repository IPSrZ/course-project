#include "arcade_machine.hpp"
#include "base_equipment.hpp"
#include "club.hpp"
#include "game_console.hpp"
#include "gaming_pc.hpp"
#include "money.hpp"
#include "payment.hpp"
#include "zone.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

int main() {
    using cyberclub::ArcadeMachine;
    using cyberclub::CardPayment;
    using cyberclub::CashPayment;
    using cyberclub::Club;
    using cyberclub::DebtPayment;
    using cyberclub::GameConsole;
    using cyberclub::GamingPC;
    using cyberclub::Money;
    using cyberclub::Payment;
    using cyberclub::ProcessPayment;
    using cyberclub::Zone;

    std::cout << std::boolalpha;

    // The polymorphic fund from LR4 item 12 now lives in std::vector INSIDE
    // the club; the base element type stores heirs of THREE kinds.
    std::cout << "=== 1. containers: vector (fund), list (waiting), map (revenue) ===\n";
    Club club;
    club.Add(std::make_unique<GamingPC>("PC-01", std::make_shared<Zone>("A-1"), "RTX-4060", 16));
    club.Add(std::make_unique<GameConsole>("Console-01", std::make_shared<Zone>("A-1"),
                                           "PlayStation 5", 2));
    club.Add(std::make_unique<GamingPC>("PC-02", std::make_shared<Zone>("B-1"), "RX-6600", 32));
    club.Add(std::make_unique<ArcadeMachine>("Arcade-01", std::make_shared<Zone>("B-2"), 40));
    club.Add(std::make_unique<GameConsole>("Console-02", std::make_shared<Zone>("B-2"),
                                           "Xbox Series X", 4));
    std::cout << "  vector<unique_ptr<BaseEquipment>>: " << club.Count()
              << " units of THREE types\n";

    club.Book("Console-01", "Ivanov");  // ok
    club.Book("Console-01", "Petrov");  // busy -> std::list waiting list (+hook)
    std::cout << "  waiting list (std::list): " << club.WaitingCount() << " guest(s)\n";
    std::cout << "  served from the front: " << club.ServeNextWaitingGuest() << "\n";
    club.Book("Arcade-01", "Sidorov");  // not bookable at all -> refused

    club.AddRevenue("A-1", Money::OfRubles(225));
    club.AddRevenue("B-1", Money::OfRubles(150));
    club.AddRevenue("A-1", Money::OfRubles(100));
    std::cout << "  revenue map (std::map sorts the keys itself):\n";
    for (const auto& [zone, amount] : club.Revenue()) {
        std::cout << "    " << zone << " -> " << amount << "\n";
    }

    // std::array + std::span: the array stays where it is, the club gets a view.
    constexpr std::array dayDurations{ 60, 90, 30 };  // CTAD: std::array<int, 3>
    const auto* pc = club.Find("PC-01");
    std::cout << "  PC-01 for the day (array -> span): "
              << club.TotalForDurations(*pc, dayDurations) << "\n";
    const std::vector<int> eveningDurations{ 45, 60, 90, 120 };
    const auto firstTwo = std::span{ eveningDurations }.first(2);  // view, no copy
    std::cout << "  first two evening sessions (span::first): "
              << club.TotalForDurations(*pc, firstTwo) << "\n";

    std::cout << "\n=== 2. sort and search algorithms ===\n";
    club.SortByTitle();  // ranges::sort, the rule is a projection lambda
    std::cout << "  after sort by title:\n";
    club.PrintFund(std::cout);
    const auto* cheapest = club.Cheapest();  // min_element by rate
    std::cout << "  cheapest: " << cheapest->Title() << " ("
              << cheapest->HourlyRate() << " rub/hour)\n";
    const auto* priciest = club.MostExpensive();  // max_element by rate
    std::cout << "  most expensive: " << priciest->Title() << " ("
              << priciest->HourlyRate() << " rub/hour)\n";
    const auto* byNumber = club.Find(3);  // find_if by inventory number
    std::cout << "  inv#3 -> " << (byNumber != nullptr ? byNumber->Title() : "not found")
              << "\n";

    std::cout << "\n=== 3. filter, copy, transform, remove ===\n";
    std::cout << "  any booked unit? " << club.HasBookedUnits() << "  (any_of)\n";
    const auto bookedCards = club.BookedUnitCards();  // copy_if + transform
    std::cout << "  booked units (copy_if + transform):\n";
    for (const auto& card : bookedCards) {
        std::cout << "    " << card << "\n";
    }
    // views::filter + views::transform: a lazy pipeline, nothing is copied.
    std::cout << "  expensive units, rate >= 100 (views::filter | views::transform):\n";
    for (const auto& card : club.Fund()
             | std::views::filter([](const auto& unit) { return unit->HourlyRate() >= 100; })
             | std::views::transform([](const auto& unit) { return unit->Describe(); })) {
        std::cout << "    " << card << "\n";
    }
    std::cout << "  Arcade-01 removed: " << club.RemoveByTitle("Arcade-01")
              << ", units left: " << club.Count() << "  (erase_if)\n";

    std::vector<int> durations{ 60, 0, 90, 0, 30 };
    durations.erase(std::remove(durations.begin(), durations.end(), 0), durations.end());
    std::cout << "  durations without zeros (remove + erase): ";
    std::ranges::copy(durations, std::ostream_iterator<int>(std::cout, " "));  // std::copy
    std::cout << "\n";
    const auto erased = std::erase_if(durations, [](int minutes) { return minutes < 60; });
    std::cout << "  erase_if(< 60 min): removed " << erased << ", left: ";
    std::ranges::copy(durations, std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\n";

    std::cout << "\n=== 4. std::variant + std::visit: one payment, three forms ===\n";
    Payment first = CashPayment{ Money::OfRubles(225) };
    Payment second = CardPayment{ "4276 **** **** 0042", Money{ 350, 0 } };
    Payment third = DebtPayment{ "Ivanov", Money{ 1102, 0 } };
    club.AddRevenue("A-1", ProcessPayment(first));
    club.AddRevenue("B-2", ProcessPayment(second));
    club.AddRevenue("A-1", ProcessPayment(third));
    std::cout << "  revenue after payments:\n";
    for (const auto& [zone, amount] : club.Revenue()) {
        std::cout << "    " << zone << " -> " << amount << "\n";
    }
    std::cout << "  total: " << club.TotalRevenue() << "\n";

    std::cout << "\n=== 5. capture by value vs by reference ===\n";
    int discount = 10;
    const auto byValue = [discount] { return discount; };  // a COPY frozen now
    const auto byRef = [&discount] { return discount; };   // reads the live variable
    discount = 25;  // changed AFTER the lambdas were created
    std::cout << "  discount: was 10, became 25\n";
    std::cout << "  byValue(): " << byValue() << "  <- captured the old copy\n";
    std::cout << "  byRef():   " << byRef() << "  <- sees the change\n";
    std::cout << "  -- a by-reference lambda must not outlive the variable --\n";

    std::cout << "\n=== 6. capture [this] in a class method ===\n";
    const auto busy = club.TitleMatcher();  // the lambda carries THIS club
    std::cout << "  TitleMatcher: \"PC-01\" present? " << busy("PC-01") << "\n";
    std::cout << "  TitleMatcher: \"PC-99\" present? " << busy("PC-99") << "\n";
    std::cout << "  -- [this] gives the lambda access to the club's own units --\n";

    std::cout << "\n=== 7. std::function in a field: replaceable behavior ===\n";
    club.Book("Console-01", "Sidorov");  // busy -> DEFAULT hook (a lambda in the field)
    club.SetWaitingListHook([](std::string_view guest) {
        std::cout << "  [sms] " << guest << ", we will call you back when a unit frees up\n";
    });
    club.Book("Console-01", "Fedorov");  // busy -> the NEW hook fires
    std::cout << "  waiting list size: " << club.WaitingCount()
              << "; the Club class did NOT change — only the lambda in the field\n";
    std::cout << "  -- compare with the LR5 behavior object (IPricingPolicy): --\n";
    std::cout << "  -- there an interface with 2 methods, here a single callable --\n";

    std::cout << "\n=== 8. generic lambda: one lambda for different containers ===\n";
    const auto printAll = [](const auto& container) {
        std::cout << "   ";
        for (const auto& item : container) {
            std::cout << item << " | ";
        }
        std::cout << "\n";
    };
    printAll(durations);            // vector<int>
    printAll(club.WaitingList());   // list<string>
    printAll(bookedCards);          // vector<string>
    std::cout << "  -- the parameter is auto: the same lambda served THREE --\n";
    std::cout << "  -- container types (see also the visit lambda in section 4) --\n";

    std::cout << "\n=== done ===\n";
    return 0;
}
