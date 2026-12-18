#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

#include "pricing.hpp"
#include "zone.hpp"

namespace cyberclub {

// LR4: abstract base class of the club equipment hierarchy.
// Name follows the Base* mask. Has state (fields) and a pure virtual method,
// so creating a BaseEquipment object is impossible — only heirs.
class BaseEquipment {
public:
    BaseEquipment(std::string_view title, std::shared_ptr<Zone> zone);
    virtual ~BaseEquipment();

    // Rule of five: a custom deep-copy ctor exists, so all five operations
    // are defined explicitly (copy/move ctors are protected, see below).
    BaseEquipment& operator=(const BaseEquipment& other);
    BaseEquipment& operator=(BaseEquipment&& other) noexcept;

    // Cloning through the base pointer: the object copies itself,
    // so the right type is preserved (no slicing).
    [[nodiscard]] virtual std::unique_ptr<BaseEquipment> Clone() const = 0;

    // Pure virtual: each equipment type has its own hourly rate.
    [[nodiscard]] virtual int HourlyRate() const = 0;

    // Has an implementation: heirs may extend it via BaseEquipment::Describe()
    // or replace it entirely.
    [[nodiscard]] virtual std::string Describe() const;

    [[nodiscard]] std::string_view Title() const;
    [[nodiscard]] int InventoryNumber() const;
    [[nodiscard]] std::string ZoneCode() const;  // LR7: for revenue by zone

    void MoveToZone(std::shared_ptr<Zone> zone);
    void RenameZone(std::string_view code);  // mutates the SHARED zone object
    void ReportToZone() const;               // passes *this to another object

    // LR5: non-virtual ON PURPOSE. Heirs may hide it with their own Category():
    // through a base pointer the BASE version runs (early binding), while the
    // virtual Describe() runs the heir version (late binding).
    [[nodiscard]] std::string Category() const;

    // LR5: the behavior object — the billing policy. Created together with
    // the unit (static configuration) and replaceable at any moment
    // (dynamic configuration) via SetPricing.
    void SetPricing(std::unique_ptr<IPricingPolicy> policy);
    [[nodiscard]] std::string PricingName() const;
    [[nodiscard]] int ChargeFor(int minutes) const;  // throws on negative minutes

    // Static members: one per class, not per object.
    [[nodiscard]] static int NextInventoryNumber();
    [[nodiscard]] static std::string NormalizeSerial(std::string_view serial);

protected:
    // Default ctor is protected: only heirs (and this class) can use it.
    BaseEquipment();

    // Copy/move ctors are protected: heirs use them in their own copy
    // operations, outside code cannot slice a heir into the base part.
    BaseEquipment(const BaseEquipment& other);
    BaseEquipment(BaseEquipment&& other) noexcept;

    // Shared part of the description; heirs build their Describe() on it.
    // Needed by heirs, hidden from the rest of the code -> protected.
    [[nodiscard]] std::string Header() const;

private:
    inline static int m_lastNumber{ 0 };  // C++17: one counter for the whole club

    int m_inventoryNumber;
    std::string m_title;
    std::shared_ptr<Zone> m_zone;
    std::unique_ptr<IPricingPolicy> m_pricing;  // LR5: owns the billing rule
};

// LR6: output operator for the whole hierarchy. It is a FREE function
// (not a member: the left operand is a stream, not the unit). It is NOT
// a friend and does not need to be: it reads nothing private — it calls
// the public VIRTUAL Describe(), so through a BaseEquipment& it prints
// the description of the REAL type of the object.
std::ostream& operator<<(std::ostream& os, const BaseEquipment& unit);

}  // namespace cyberclub
