#pragma once

#include "base_equipment.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace cyberclub {

// final: game consoles are a leaf of the hierarchy — extending them further
// (e.g. a "handheld console" as a subtype) makes no sense in this project.
class GameConsole final : public BaseEquipment {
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

    [[nodiscard]] const std::string& platform() const;
    [[nodiscard]] int controllers() const;

private:
    std::string m_platform;
    int m_controllers;
};

}  // namespace cyberclub
