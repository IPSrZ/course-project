#include "repair_ticket.hpp"

#include "club_error.hpp"
#include "place.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

int RepairTicket::s_lastId = 0;  // статический: один на все заявки клуба

RepairTicket::RepairTicket(const Place* place, std::string reason)
    : m_id{ ++s_lastId },
      m_place{ place },
      m_reason{ reason } {
    // причина обязательна: пустая строка — «причина не указана»
    const auto first = m_reason.find_first_not_of(" \t");
    if (first == std::string::npos) {
        m_reason = "причина не указана";
    } else {
        const auto last = m_reason.find_last_not_of(" \t");
        m_reason = m_reason.substr(first, last - first + 1);
    }
}

void RepairTicket::Close() {
    if (!m_open) {
        throw ClubError{ "заявка №" + std::to_string(m_id) + " уже закрыта" };
    }
    m_open = false;
}

bool RepairTicket::IsDone() const {
    return !m_open;
}

bool RepairTicket::IsOpen() const {
    return m_open;
}

const Place* RepairTicket::GetPlace() const {
    return m_place;
}

const std::string& RepairTicket::Reason() const {
    return m_reason;
}

int RepairTicket::Id() const {
    return m_id;
}

std::string ToString(const RepairTicket& ticket) {
    return "Заявка №" + std::to_string(ticket.Id()) + " [место №"
           + std::to_string(ticket.GetPlace()->Number()) + "] «" + ticket.Reason()
           + "» — " + (ticket.IsOpen() ? "открыта" : "выполнена");
}

}  // namespace cyberclub
