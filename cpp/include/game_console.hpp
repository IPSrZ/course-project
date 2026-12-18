#pragma once

#include "base_equipment.hpp"
#include "bookable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace cyberclub {

// final: game consoles are a leaf of the hierarchy — extending them further
// (e.g. a "handheld console" as a subtype) makes no sense in this project.
// LR5: the console also implements the IBookable contract.
class GameConsole final : public BaseEquipment, public IBookable {
public:
    GameConsole(std::string_view title, std::shared_ptr<Zone> zone, std::string_view platform,
                int controllers);
    ~GameConsole() override;

    GameConsole(const GameConsole&) = default;
    GameConsole& operator=(const GameConsole&) = default;
    GameConsole(GameConsole&&) noexcept = default;
    GameConsole& operator=(GameConsole&&) noexcept = default;

    [[nodiscard]] int HourlyRate() const override;
    [[nodiscard]] std::string Describe() const override;  // replaces the base version
    [[nodiscard]] std::unique_ptr<BaseEquipment> Clone() const override;

    // Hides BaseEquipment::Category (non-virtual on purpose): through a base
    // pointer the BASE version is chosen — the early binding demo.
    [[nodiscard]] std::string Category() const;

    // IBookable contract (LR5).
    void BookFor(std::string_view visitor) override;
    void CancelBooking() override;
    [[nodiscard]] bool IsBooked() const override;

    [[nodiscard]] const std::string& platform() const;
    [[nodiscard]] int controllers() const;

private:
    std::string m_platform;
    int m_controllers;
    std::string m_bookedBy;  // IBookable state: empty string = no booking
};

}  // namespace cyberclub
