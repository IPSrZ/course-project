#include "game_console.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

GameConsole::GameConsole(std::string_view title, std::shared_ptr<Zone> zone,
                         std::string_view platform, int controllers)
    : BaseEquipment{ title, std::move(zone) }
    , m_platform{ platform }
    , m_controllers{ controllers } {
    std::cout << "[ctor] GameConsole: " << title << " (" << m_platform << ", " << m_controllers
              << " controllers)\n";
}

GameConsole::~GameConsole() {
    std::cout << "[dtor] ~GameConsole: " << (Title().empty() ? "(moved-out)" : Title()) << "\n";
}

int GameConsole::HourlyRate() const {
    return 100;
}

std::string GameConsole::Describe() const {
    // Replaces the base method completely, no BaseEquipment::Describe() call.
    return "Console \"" + std::string(Title()) + "\" on " + m_platform + ", "
           + std::to_string(m_controllers) + " controllers, rate "
           + std::to_string(HourlyRate()) + " rub/hour";
}

std::unique_ptr<BaseEquipment> GameConsole::Clone() const {
    return std::make_unique<GameConsole>(*this);
}

const std::string& GameConsole::platform() const {
    return m_platform;
}

int GameConsole::controllers() const {
    return m_controllers;
}

}  // namespace cyberclub
