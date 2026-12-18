#include "arcade_machine.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

ArcadeMachine::ArcadeMachine(std::string_view title, std::shared_ptr<Zone> zone, int gamesCount)
    : BaseEquipment{ title, std::move(zone) }
    , m_gamesCount{ gamesCount } {
    std::cout << "[ctor] ArcadeMachine: " << title << " (" << m_gamesCount << " games)\n";
}

ArcadeMachine::~ArcadeMachine() {
    std::cout << "[dtor] ~ArcadeMachine: " << (Title().empty() ? "(moved-out)" : Title()) << "\n";
}

int ArcadeMachine::HourlyRate() const {
    return 80;
}

std::string ArcadeMachine::Describe() const {
    // Replaces the base method completely, no BaseEquipment::Describe() call.
    return "Arcade machine \"" + std::string(Title()) + "\", " + std::to_string(m_gamesCount)
           + " games, rate " + std::to_string(HourlyRate()) + " rub/hour";
}

std::unique_ptr<BaseEquipment> ArcadeMachine::Clone() const {
    return std::make_unique<ArcadeMachine>(*this);
}

std::string ArcadeMachine::Category() const {
    return "arcade machine";
}

int ArcadeMachine::gamesCount() const {
    return m_gamesCount;
}

}  // namespace cyberclub
