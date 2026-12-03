#include "base_equipment.hpp"
#include "game_console.hpp"
#include "gaming_pc.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

int main() {
    using cyberclub::BaseEquipment;
    using cyberclub::GameConsole;
    using cyberclub::GamingPC;
    using cyberclub::Zone;

    std::cout << "=== 1. ctor/dtor order: base first, destroyed in reverse ===\n";
    {
        GamingPC pc("PC-01", std::make_shared<Zone>("A-1"), "RTX-4060", 16);
        std::cout << "-- leave the block: ~GamingPC runs first, then ~BaseEquipment --\n";
    }
    {
        GamingPC blank;  // default ctor (protected in the base, public in the heir)
        std::cout << "-- unnamed unit: default ctor chain --\n";
    }

    std::cout << "\n=== 2. virtual dtor: destruction via base pointer ===\n";
    {
        std::unique_ptr<BaseEquipment> item =
            std::make_unique<GamingPC>("PC-02", std::make_shared<Zone>("A-2"), "i5-12400", 8);
        item.reset();  // virtual ~BaseEquipment -> ~GamingPC runs too
        std::cout << "-- without virtual, only ~BaseEquipment would run: UB, GPU/RAM leak --\n";
    }

    std::cout << "\n=== 3. polymorphic array via unique_ptr<BaseEquipment> ===\n";
    {
        std::vector<std::unique_ptr<BaseEquipment>> fund;
        fund.push_back(
            std::make_unique<GamingPC>("PC-03", std::make_shared<Zone>("B-1"), "RX-6600", 32));
        fund.push_back(std::make_unique<GameConsole>("Console-03", std::make_shared<Zone>("B-1"),
                                                     "PlayStation 5", 2));
        fund.push_back(std::make_unique<GameConsole>("Console-04", std::make_shared<Zone>("B-2"),
                                                     "Xbox Series X", 4));
        for (const auto& item : fund) {  // one interface for all heirs
            std::cout << "  inv#" << item->InventoryNumber() << ": " << item->Describe() << "\n";
            item->ReportToZone();
        }
        std::cout << "-- leave the block: dtors run in reverse creation order --\n";
    }

    std::cout << "\n=== 4. shallow copy: both units share ONE zone (shared_ptr) ===\n";
    {
        auto sharedZone = std::make_shared<Zone>("C-1");
        std::cout << "use_count after create: " << sharedZone.use_count() << "\n";
        GamingPC first("PC-10", sharedZone, "RTX-4060", 16);
        GamingPC second("PC-11", sharedZone, "RTX-4070 Ti", 16);
        std::cout << "use_count with two units: " << sharedZone.use_count() << "\n";
        second.RenameZone("C-9");  // renames the ONE shared zone object
        std::cout << "first sees:  " << first.Describe() << "\n";
        std::cout << "second sees: " << second.Describe() << "\n";
        std::cout << "-- one change affected both: that is shallow copy semantics --\n";
    }

    std::cout << "\n=== 5. deep copy: copy ctor + Clone() ===\n";
    {
        GamingPC original("PC-20", std::make_shared<Zone>("D-1"), "RTX-4060", 16);
        GamingPC copy = original;  // deep: the copy owns its own zone
        copy.RenameZone("D-7");
        std::cout << "original: " << original.Describe() << "\n";
        std::cout << "copy:     " << copy.Describe() << "\n";
        std::cout << "-- original kept zone D-1: deep copy is independent --\n";

        std::unique_ptr<BaseEquipment> item =
            std::make_unique<GameConsole>("Console-20", nullptr, "Switch 2", 2);
        std::unique_ptr<BaseEquipment> twin = item->Clone();  // right type preserved
        std::cout << "clone of inv#" << item->InventoryNumber() << " is inv#"
                  << twin->InventoryNumber() << ": " << twin->Describe() << "\n";
    }

    std::cout << "\n=== 6. move: the zone handle is taken, not copied ===\n";
    {
        GamingPC donor("PC-30", std::make_shared<Zone>("E-1"), "RTX-3060", 12);
        GamingPC moved = std::move(donor);  // move ctor: identity + zone transferred
        std::cout << "moved owns: " << moved.Describe() << "\n";
        GamingPC target("PC-31", std::make_shared<Zone>("E-2"), "RX-7600", 8);
        std::cout << "-- target releases its old zone (E-2) at the moment of assignment --\n";
        target = std::move(moved);  // move assignment
        std::cout << "target owns: " << target.Describe() << "\n";
        std::cout << "-- donor and moved are now empty shells (moved-out) --\n";
    }

    std::cout << "\n=== 7. strings: concat, find, substr, compare ===\n";
    {
        const std::string serial = BaseEquipment::NormalizeSerial("RX-6600-XT");
        std::cout << "normalized serial: " << serial << "\n";

        const std::string gpu = "GeForce RTX-4060 OC";
        const std::size_t pos = gpu.find("RTX");
        if (pos != std::string::npos) {
            std::cout << "model at pos " << pos << ": " << gpu.substr(pos, 8) << "\n";
        }
        if (gpu == "GeForce RTX-4060 OC") {
            std::cout << "compare: exact match\n";
        }
        const std::string label = "PC-01 @ " + gpu;
        std::cout << "label: " << label << "\n";
    }

    std::cout << "\n=== 8. this: self-assignment, chain, pass *this ===\n";
    {
        GamingPC a("PC-40", std::make_shared<Zone>("F-1"), "RTX-4070", 16);
        GamingPC b("PC-41", std::make_shared<Zone>("F-2"), "RTX-4070", 16);
        GamingPC c("PC-42", std::make_shared<Zone>("F-3"), "RTX-4060", 8);

        a = a;  // self-assignment: ignored, object stays intact
        std::cout << "after a = a: " << a.Describe() << "\n";

        c = b = a;  // operator= returns *this -> chaining works
        std::cout << "after c = b = a:\n  a: " << a.Describe() << "\n  b: " << b.Describe()
                  << "\n  c: " << c.Describe() << "\n";
        b.RenameZone("F-9");
        std::cout << "  a still: " << a.Describe() << "\n  b now:   " << b.Describe() << "\n";
        a.ReportToZone();  // *this passed to Zone::Report
    }

    std::cout << "\n=== 9. static members: one counter for the whole club ===\n";
    {
        std::cout << "next inventory number: " << BaseEquipment::NextInventoryNumber() << "\n";
        std::cout << "and next one: " << BaseEquipment::NextInventoryNumber() << "\n";
        GamingPC pc("PC-50", std::make_shared<Zone>("G-1"), "RTX-4090", 24);
        std::cout << "created inv#" << pc.InventoryNumber() << " (counter keeps rising)\n";
    }

    std::cout << "\n=== done ===\n";
    return 0;
}
