#pragma once

#include "base_equipment.hpp"
#include "bookable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace cyberclub {

// Gaming PC: a gaming PC IS a unit of club equipment (public inheritance)
// and CAN be booked in advance (implements the IBookable contract).
// LR5: multiple inheritance — one base class with state + an interface.
class GamingPC : public BaseEquipment, public IBookable {
public:
    GamingPC();
    GamingPC(std::string_view title, std::shared_ptr<Zone> zone, std::string_view gpu, int ramGb);
    ~GamingPC() override;

    // Rule of five: the base part is deep-copied by the base ctor,
    // the fields (std::string, int) copy themselves — defaults are correct.
    GamingPC(const GamingPC&) = default;
    GamingPC& operator=(const GamingPC&) = default;
    GamingPC(GamingPC&&) noexcept = default;
    GamingPC& operator=(GamingPC&&) noexcept = default;

    [[nodiscard]] int HourlyRate() const override;
    [[nodiscard]] std::string Describe() const override;  // extends the base version
    [[nodiscard]] std::unique_ptr<BaseEquipment> Clone() const override;

    // Hides BaseEquipment::Category (non-virtual on purpose): through a base
    // pointer the BASE version is chosen — the early binding demo.
    [[nodiscard]] std::string Category() const;

    // IBookable contract (LR5).
    void BookFor(std::string_view visitor) override;
    void CancelBooking() override;
    [[nodiscard]] bool IsBooked() const override;

    [[nodiscard]] const std::string& gpu() const;
    [[nodiscard]] int ramGb() const;

private:
    std::string m_gpu;
    int m_ramGb;
    std::string m_bookedBy;  // IBookable state: empty string = no booking
};

}  // namespace cyberclub
