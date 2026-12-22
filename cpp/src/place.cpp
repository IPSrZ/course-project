#include "place.hpp"

#include "club_error.hpp"
#include "repair_ticket.hpp"
#include "session.hpp"
#include "tariff.hpp"
#include "zone.hpp"

#include <sstream>
#include <utility>

namespace cyberclub {

Place::Place(int number, Zone* zone, const Tariff* tariff,
             std::vector<Hardware> peripherals)
    : m_number{ number }, m_zone{ zone }, m_tariff{ tariff },
      m_peripherals{ std::move(peripherals) } {
    // Кратность 1..* из диаграммы — проверка «не пусто» в конструкторе
    if (m_peripherals.empty()) {
        throw ClubError{ "место №" + std::to_string(m_number)
                         + " без периферии создать нельзя: кратность 1..*" };
    }
    m_zone->AddPlace(this);  // обе стороны агрегации заполняются вместе
}

bool Place::IsFree() const {
    // Истинно ТОЛЬКО для «Свободно»: правила 1 и 4 живут здесь, в одном месте.
    return m_state == PlaceState::Free;
}

int Place::Number() const {
    return m_number;
}

PlaceState Place::State() const {
    return m_state;
}

const Zone* Place::GetZone() const {
    return m_zone;
}

const Tariff* Place::GetTariff() const {
    return m_tariff;
}

Session* Place::CurrentSession() const {
    return m_currentSession;
}

RepairTicket* Place::OpenTicket() const {
    for (const auto& ticket : m_repairTickets) {
        if (ticket->IsOpen()) {
            return ticket.get();
        }
    }
    return nullptr;
}

const std::vector<std::unique_ptr<RepairTicket>>& Place::Tickets() const {
    return m_repairTickets;
}

void Place::Take(Session* session) {
    if (m_state != PlaceState::Free) {
        throw ClubError{ "место №" + std::to_string(m_number)
                         + " не свободно (" + ToString(m_state) + ")" };
    }
    m_state = PlaceState::Busy;  // «Свободно» -> «Занято»
    m_currentSession = session;
}

void Place::Release() {
    if (m_state != PlaceState::Busy) {
        throw ClubError{ "место №" + std::to_string(m_number)
                         + " не занято — освобождать нечего" };
    }
    m_state = PlaceState::Free;  // «Занято» -> «Свободно»
    m_currentSession = nullptr;
}

RepairTicket* Place::MarkBroken(const std::string& reason) {
    if (m_state == PlaceState::Busy) {
        // правило 7: сначала сеанс закрывается, потом место выводится из строя
        throw ClubError{ "место №" + std::to_string(m_number)
                         + " с активным сеансом нельзя сломать (правило 7)" };
    }
    if (m_state == PlaceState::Broken) {
        throw ClubError{ "место №" + std::to_string(m_number)
                         + " уже сломано — повторная регистрация отклонена" };
    }
    m_state = PlaceState::Broken;
    // Композиция в действии: часть СОЗДАЁТСЯ целым и живёт в его истории.
    auto ticket = std::make_unique<RepairTicket>(this, reason);
    RepairTicket* raw = ticket.get();
    m_repairTickets.push_back(std::move(ticket));
    return raw;
}

void Place::SendToRepair() {
    if (m_state != PlaceState::Broken) {
        throw ClubError{ "в ремонт переводят только сломанное место (сейчас: "
                         + ToString(m_state) + ")" };
    }
    m_state = PlaceState::InRepair;  // «Сломано» -> «В ремонте»
}

void Place::FinishRepair() {
    if (m_state != PlaceState::InRepair) {
        throw ClubError{ "ремонт завершают только у места в ремонте (сейчас: "
                         + ToString(m_state) + ")" };
    }
    m_state = PlaceState::Free;  // «В ремонте» -> «Свободно»
}

std::string Place::Describe() const {
    std::ostringstream os;
    os << "№" << m_number << " [" << m_zone->Name() << "] — " << ToString(m_state)
       << ", " << m_tariff->Name() << "; периферия: ";
    for (std::size_t i = 0; i < m_peripherals.size(); ++i) {
        if (i != 0) {
            os << ", ";
        }
        os << m_peripherals[i].Model();
    }
    return os.str();
}

}  // namespace cyberclub
