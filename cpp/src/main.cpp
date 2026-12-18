#include "arcade_machine.hpp"
#include "base_equipment.hpp"
#include "booking_desk.hpp"
#include "club.hpp"
#include "game_console.hpp"
#include "gaming_pc.hpp"
#include "money.hpp"
#include "total_charge.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <string>

int main() {
    using cyberclub::ArcadeMachine;
    using cyberclub::BookingDesk;
    using cyberclub::Club;
    using cyberclub::GameConsole;
    using cyberclub::GamingPC;
    using cyberclub::Money;
    using cyberclub::TotalCharge;
    using cyberclub::Zone;

    std::cout << std::boolalpha;

    // The fund is shared by several demos: the club owns its units.
    Club club;
    club.Add(std::make_unique<GamingPC>("PC-01", std::make_shared<Zone>("A-1"), "RTX-4060", 16));
    club.Add(std::make_unique<GameConsole>("Console-01", std::make_shared<Zone>("A-1"),
                                           "PlayStation 5", 2));
    club.Add(std::make_unique<ArcadeMachine>("Arcade-01", std::make_shared<Zone>("B-2"), 40));

    std::cout << "=== 1. overloaded Find: by title and by inventory number ===\n";
    {
        // Same name, two parameter lists: the compiler picked the version
        // by the ARGUMENT type — this is static (compile-time) polymorphism.
        const auto* byTitle = club.Find("Console-01");
        const auto* byNumber = club.Find(1);
        const auto* missing = club.Find("Soda machine");
        std::cout << "  [by title]  \"Console-01\" -> inv#" << byTitle->InventoryNumber() << "\n";
        std::cout << "  [by number] 1 -> " << byNumber->Title() << "\n";
        std::cout << "  [missing]   \"Soda machine\" -> " << (missing == nullptr ? "nullptr" : "?")
                  << " (not found is a normal result, not an error)\n";
        std::cout << "  -- one NAME, two PARAMETER lists: the version was chosen at --\n";
        std::cout << "  -- compile time; constructors are NOT used for this demo --\n";
    }

    std::cout << "\n=== 2. operators: comparisons and arithmetic on Money ===\n";
    {
        GamingPC pc("PC-02", std::make_shared<Zone>("A-3"), "RTX-4060", 16);
        const Money session = Money::OfRubles(pc.ChargeFor(90));  // 90 min * 150/60 = 225
        const Money bookingFee{ 50, 50 };
        const Money total = session + bookingFee;   // operator+ (defined through +=)

        std::cout << "  session 90 min:            " << session << "\n";
        std::cout << "  session + fee " << bookingFee << " -> " << total
                  << "     (operator+)\n";
        Money payable = session;
        payable += bookingFee;                       // operator+= (member, changes *this)
        std::cout << "  payable += fee -> " << payable << "      (operator+=)\n";
        const Money fourVisits = payable * 4;        // operator* (defined through *=)
        std::cout << "  payable * 4 visits -> " << fourVisits << "   (operator*)\n";
        Money twoDays = fourVisits;
        twoDays *= 2;                                // operator*= (member)
        std::cout << "  twoDays *= 2 -> " << twoDays << "     (operator*=)\n";

        std::cout << "  session == Money{225, 0} -> " << (session == Money{ 225, 0 })
                  << "   (operator==, defaulted)\n";
        std::cout << "  session <  total          -> " << (session < total)
                  << "   (operator< generated from <=>)\n";
        std::cout << "  total    >  bookingFee   -> " << (total > bookingFee)
                  << "   (operator> generated from <=>)\n";
        std::cout << "  -- canonical form (kopecks 0..99) lets == and <=> be defaulted --\n";
    }

    std::cout << "\n=== 3. friend operator<< and the hierarchy operator<< ===\n";
    {
        // Money: the operator is NOT a member (stream on the left), so the
        // class declares it a FRIEND to read m_rubles/m_kopecks directly.
        std::cout << "  friend << on Money: " << Money{ 1000, 5 } << " <- private fields"
                  << "\n";

        // Hierarchy: operator<< takes BaseEquipment& and prints the REAL type
        // of every unit — the virtual Describe() runs inside. No friend needed.
        std::cout << "  fund printed through BaseEquipment& (virtual Describe):\n";
        club.PrintFund(std::cout);
        std::cout << "  -- Money's << needed friend; the hierarchy's << works via the --\n";
        std::cout << "  -- public virtual interface, so friend would be unnecessary --\n";
    }

    std::cout << "\n=== 4. template function with a concept ===\n";
    {
        GamingPC pc("PC-03", std::make_shared<Zone>("C-1"), "RTX-4070", 16);
        GameConsole console("Console-03", std::make_shared<Zone>("C-1"), "Xbox Series X", 4);

        const Money pcTotal = TotalCharge(pc, 90, 3);        // T = GamingPC
        const Money consoleTotal = TotalCharge(console, 30, 5);  // T = GameConsole
        std::cout << "  TotalCharge(GamingPC, 90 min, 3 visits)    -> " << pcTotal << "\n";
        std::cout << "  TotalCharge(GameConsole, 30 min, 5 visits) -> " << consoleTotal
                  << "\n";
        // The concept Priced is checked at COMPILE time. The invalid calls
        // stay commented — uncommenting them breaks the build:
        //   TotalCharge(42, 90, 3);       // int has no ChargeFor
        //   TotalCharge(club, 90, 3);     // Club has no ChargeFor
        std::cout << "  -- commented calls above do NOT compile: the concept rejects --\n";
        std::cout << "  -- types without const ChargeFor(int) -> int --\n";
    }

    std::cout << "\n=== 5. template class with std::derived_from ===\n";
    {
        // The class parameter T is constrained: only heirs of BaseEquipment
        // (LR4 hierarchy) may instantiate BookingDesk.
        BookingDesk<GamingPC> pcDesk(std::make_unique<GamingPC>("PC-04", std::make_shared<Zone>("D-1"),
                                                                "RX-7600", 16));
        BookingDesk<GameConsole> consoleDesk(std::make_unique<GameConsole>(
            "Console-04", std::make_shared<Zone>("D-1"), "PlayStation 5", 2));
        BookingDesk<ArcadeMachine> arcadeDesk(std::make_unique<ArcadeMachine>(
            "Arcade-04", std::make_shared<Zone>("D-2"), 60));

        pcDesk.TryBook("Ivanov");      // GamingPC is BookableUnit -> books
        consoleDesk.TryBook("Petrov"); // GameConsole — the same contract
        arcadeDesk.TryBook("Guest");   // decided at COMPILE time: refusal branch

        std::cout << "  pcDesk card: " << pcDesk.Card() << "\n";
        std::cout << "  pcDesk 60 min: " << pcDesk.ChargeFor(60) << " rub\n";
        // Template METHOD with its own parameter U — compare rates of
        // DIFFERENT types.
        std::cout << "  pcDesk rate < console rate?     "
                  << pcDesk.RateIsLowerThan(consoleDesk.unit()) << "\n";
        std::cout << "  arcadeDesk rate < pcDesk rate?  "
                  << arcadeDesk.RateIsLowerThan(pcDesk.unit()) << "\n";
        // BookingDesk<std::string> broken;  // does NOT compile: std::string
        //                                   // is not derived_from BaseEquipment
        std::cout << "  -- BookingDesk<std::string> would not compile (concept), --\n";
        std::cout << "  -- used with TWO types here: GamingPC and GameConsole (+Arcade) --\n";
    }

    std::cout << "\n=== done ===\n";
    return 0;
}
