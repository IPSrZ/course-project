#include "arcade_machine.hpp"
#include "base_equipment.hpp"
#include "bookable.hpp"
#include "club_exceptions.hpp"
#include "game_console.hpp"
#include "gaming_pc.hpp"
#include "pricing.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using cyberclub::BaseEquipment;
using cyberclub::IBookable;

// LR5 item 2: the function works through the INTERFACE ONLY. It does not know
// GamingPC or GameConsole — any future bookable class would fit unchanged.
void ServeBooking(IBookable& unit, std::string_view visitor) {
    unit.BookFor(visitor);  // contract call: the unit itself knows how to book
    std::cout << "  [serve] booked? " << (unit.IsBooked() ? "yes" : "no")
              << " — the function knows only IBookable\n";
}

// LR5 item 5: runtime type check. Through BaseEquipment& it is impossible to
// see whether the unit supports booking at all — dynamic_cast asks the object.
// To a POINTER: nullptr means "does not implement". To a REFERENCE it would
// throw std::bad_cast instead.
void TryBook(BaseEquipment& unit, std::string_view visitor) {
    if (auto* bookable = dynamic_cast<IBookable*>(&unit)) {
        bookable->BookFor(visitor);
    } else {
        std::cout << "  [book] " << unit.Title()
                  << ": booking is not supported — on-site play only\n";
    }
}

}  // namespace

int main() {
    using cyberclub::ArcadeMachine;
    using cyberclub::FixedRateBilling;
    using cyberclub::GameConsole;
    using cyberclub::GamingPC;
    using cyberclub::HourlyRoundedBilling;
    using cyberclub::Zone;

    std::cout << "=== 1. interface IBookable: code works through the contract ===\n";
    {
        GamingPC pc("PC-01", std::make_shared<Zone>("A-1"), "RTX-4060", 16);
        GameConsole console("Console-01", std::make_shared<Zone>("A-1"), "PlayStation 5", 2);

        ServeBooking(pc, "Ivanov");       // a GamingPC, but the function does not know it
        ServeBooking(console, "Petrov");  // a GameConsole — the same contract

        IBookable& asInterface = console;  // reference of the interface type
        std::cout << "  [serve] console booked via IBookable&: "
                  << (asInterface.IsBooked() ? "yes" : "no") << "\n";
        asInterface.CancelBooking();  // released through the same contract
        std::cout << "  [serve] after cancel: " << (asInterface.IsBooked() ? "yes" : "no")
                  << "\n";
        std::cout << "  -- ServeBooking never mentions GamingPC/GameConsole: --\n";
        std::cout << "  -- two classes implement the contract, a third one may appear --\n";
    }

    std::cout << "\n=== 2. multiple inheritance: BaseEquipment + IBookable ===\n";
    {
        // Two base parts: state from BaseEquipment, contract from IBookable
        // (the interface has no fields, so it adds no construction output).
        GamingPC pc("PC-02", std::make_shared<Zone>("B-1"), "RX-6600", 32);
        ArcadeMachine arcade("Arcade-02", std::make_shared<Zone>("B-2"), 40);
        std::cout << "  " << pc.Describe() << "\n";
        std::cout << "  " << arcade.Describe() << "\n";
        std::cout << "  -- ArcadeMachine has NO IBookable part: booking is not for it --\n";
    }

    std::cout << "\n=== 3. early vs late binding ===\n";
    {
        std::unique_ptr<BaseEquipment> item =
            std::make_unique<GamingPC>("PC-03", std::make_shared<Zone>("C-1"), "RTX-4070", 16);

        // Non-virtual: chosen at COMPILE time by the POINTER type.
        std::cout << "  item->Category(): " << item->Category()
                  << "   <- early binding (pointer: BaseEquipment)\n";
        // Virtual: chosen at RUNTIME by the real type of the object.
        std::cout << "  item->Describe(): " << item->Describe()
                  << "\n    <- late binding (object: GamingPC)\n";

        GamingPC direct("PC-04", std::make_shared<Zone>("C-2"), "RTX-4060", 8);
        std::cout << "  direct.Category(): " << direct.Category()
                  << "   <- early binding (variable: GamingPC)\n";
        std::cout << "  -- Category() hides, not overrides: make it virtual if the heir --\n";
        std::cout << "  -- version must run through a base pointer --\n";
    }

    std::cout << "\n=== 4. dynamic_cast: does the unit implement IBookable? ===\n";
    {
        std::vector<std::unique_ptr<BaseEquipment>> fund;
        fund.push_back(
            std::make_unique<GamingPC>("PC-05", std::make_shared<Zone>("D-1"), "RX-7600", 16));
        fund.push_back(std::make_unique<GameConsole>("Console-05", std::make_shared<Zone>("D-1"),
                                                     "Xbox Series X", 4));
        fund.push_back(std::make_unique<ArcadeMachine>("Arcade-05", std::make_shared<Zone>("D-2"),
                                                       60));
        for (auto& unit : fund) {
            TryBook(*unit, "Guest");
        }
        std::cout << "  -- a long if/else chain over concrete types would be a smell: --\n";
        std::cout << "  -- every new heir would need edits in all such chains --\n";
    }

    std::cout << "\n=== 5. configuration: the billing policy object ===\n";
    {
        GamingPC pc("PC-06", std::make_shared<Zone>("E-1"), "RTX-4090", 24);
        // Static configuration: the policy is created together with the unit.
        std::cout << "  policy: " << pc.PricingName() << "\n";
        std::cout << "  90 min on 150 rub/hour: " << pc.ChargeFor(90) << " rub\n";

        // Dynamic configuration: the policy is replaced at RUNTIME.
        pc.SetPricing(std::make_unique<HourlyRoundedBilling>());
        std::cout << "  policy: " << pc.PricingName() << "\n";
        std::cout << "  90 min on 150 rub/hour: " << pc.ChargeFor(90) << " rub\n";

        pc.SetPricing(std::make_unique<FixedRateBilling>(350));
        std::cout << "  policy: " << pc.PricingName() << "\n";
        std::cout << "  90 min on 150 rub/hour: " << pc.ChargeFor(90) << " rub\n";
        std::cout << "  -- same object, same minutes, different behavior: the policy --\n";
        std::cout << "  -- object owns the rule, the unit just delegates to it --\n";
    }

    std::cout << "\n=== 6. exceptions: domain rules instead of silent refusals ===\n";
    {
        GameConsole console("Console-06", std::make_shared<Zone>("F-1"), "PlayStation 5", 2);
        GamingPC pc("PC-06", std::make_shared<Zone>("F-1"), "RTX-4060", 16);

        console.BookFor("Ivanov");  // success: the rule allows it
        try {                       // protected block
            console.BookFor("Petrov");  // rule violated: already booked -> throw
            std::cout << "  [unreachable] the throw left the try block\n";
        } catch (const cyberclub::AlreadyBookedError& error) {  // most specific FIRST
            std::cout << "  [catch 1] AlreadyBookedError: " << error.what()
                      << " -> Petrov goes to the waiting list\n";
        } catch (const cyberclub::ClubError& error) {  // then the domain base
            std::cout << "  [catch 2] ClubError: " << error.what() << "\n";
        } catch (const std::exception& error) {  // most general LAST
            std::cout << "  [catch 3] std::exception: " << error.what() << "\n";
        }

        try {
            console.CancelBooking();  // ok: releases Ivanov's booking
            console.CancelBooking();  // rule violated: nothing to cancel -> throw
        } catch (const cyberclub::NotBookedError& error) {  // specific again
            std::cout << "  [catch 1] NotBookedError: " << error.what() << "\n";
        } catch (const cyberclub::ClubError& error) {
            std::cout << "  [catch 2] ClubError: " << error.what() << "\n";
        } catch (const std::exception& error) {
            std::cout << "  [catch 3] std::exception: " << error.what() << "\n";
        }

        try {
            (void)pc.ChargeFor(-30);  // logic_error branch: NOT a ClubError...
        } catch (const cyberclub::ClubError& error) {  // ...so this one misses it
            std::cout << "  [catch] ClubError: " << error.what() << "\n";
        } catch (const std::exception& error) {  // ...and this one gets it
            std::cout << "  [catch] std::exception (logic_error branch): " << error.what()
                      << "\n";
        }

        std::cout << "  -- stack unwinding: locals are destroyed while the exception --\n";
        try {
            GamingPC temp("PC-TEMP", std::make_shared<Zone>("F-9"), "RTX-3080", 10);
            temp.BookFor("Guest");
            TryBook(temp, "Second");  // throws AlreadyBookedError out of the block
        } catch (const cyberclub::ClubError& error) {
            std::cout << "  [catch] " << error.what() << "\n";
            std::cout << "  -- [dtor] lines above ran BEFORE the catch: unwinding done, --\n";
            std::cout << "  -- the unique_ptr policy was released too (RAII, no leaks) --\n";
        }
    }

    std::cout << "\n=== 7. noexcept moves: ownership transfer, moved-out shell ===\n";
    {
        GamingPC donor("PC-07", std::make_shared<Zone>("G-1"), "RTX-3080", 10);
        GamingPC moved = std::move(donor);  // move ctor: noexcept, never throws
        std::cout << "  moved owns: " << moved.Describe() << "\n";
        try {
            (void)donor.ChargeFor(30);  // the moved-out shell has no policy left
        } catch (const std::logic_error& error) {
            std::cout << "  [catch] " << error.what() << " (moved-out shell is unusable)\n";
        }
        std::cout << "  -- dtors and move operations are noexcept: an exception inside --\n";
        std::cout << "  -- them during unwinding would terminate the program --\n";
    }

    std::cout << "\n=== done ===\n";
    return 0;
}
