#pragma once

#include "base_equipment.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace cyberclub {

// Arcade machine: a unit of club equipment that can NOT be booked in advance —
// guests play on it on site only. Deliberately does NOT implement IBookable:
// the dynamic_cast demo (LR5) relies on that.
class ArcadeMachine : public BaseEquipment {
public:
    ArcadeMachine(std::string_view title, std::shared_ptr<Zone> zone, int gamesCount);
    ~ArcadeMachine() override;

    ArcadeMachine(const ArcadeMachine&) = default;
    ArcadeMachine& operator=(const ArcadeMachine&) = default;
    ArcadeMachine(ArcadeMachine&&) noexcept = default;
    ArcadeMachine& operator=(ArcadeMachine&&) noexcept = default;

    [[nodiscard]] int HourlyRate() const override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseEquipment> Clone() const override;

    // Hides BaseEquipment::Category (non-virtual on purpose): through a base
    // pointer the BASE version is chosen — the early binding demo.
    [[nodiscard]] std::string Category() const;

    [[nodiscard]] int gamesCount() const;

private:
    int m_gamesCount;
};

}  // namespace cyberclub
