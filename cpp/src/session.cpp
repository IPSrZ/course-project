#include "session.hpp"

#include "client.hpp"
#include "club_error.hpp"
#include "place.hpp"
#include "tariff.hpp"

#include <sstream>
#include <string>

namespace cyberclub {

Session::Session(int id, Client* client, Place* place, ClubTime start)
    : m_id{ id }, m_client{ client }, m_place{ place }, m_start{ start } {
}

void Session::Finish(ClubTime moment) {
    if (!m_active) {
        throw ClubError{ "сеанс №" + std::to_string(m_id) + " уже завершён" };
    }
    if (!moment.IsAfter(m_start)) {  // строго позже: длительность > 0 (правило 5)
        throw InvalidDurationError{ moment.Minus(m_start) };
    }
    m_end = moment;
    m_active = false;
}

int Session::DurationMinutes() const {
    if (m_active) {
        throw ClubError{ "сеанс №" + std::to_string(m_id)
                         + " ещё идёт — длительность не зафиксирована" };
    }
    return m_end.Minus(m_start);
}

Money Session::Cost() const {
    // Полиморфный вызов: сеанс не знает, поминутный тариф или почасовой.
    return m_place->GetTariff()->Cost(DurationMinutes());
}

void Session::MarkPaid() {
    if (m_paid) {
        throw ClubError{ "сеанс №" + std::to_string(m_id) + " уже оплачен" };
    }
    m_paid = true;
}

bool Session::IsActive() const {
    return m_active;
}

bool Session::IsPaid() const {
    return m_paid;
}

int Session::Id() const {
    return m_id;
}

Client* Session::GetClient() const {
    return m_client;
}

Place* Session::GetPlace() const {
    return m_place;
}

const ClubTime& Session::Start() const {
    return m_start;
}

const ClubTime& Session::End() const {
    return m_end;
}

std::string ToString(const Session& session) {
    std::ostringstream os;
    os << "Сеанс №" << session.Id() << ": " << session.GetClient()->Name()
       << " на месте №" << session.GetPlace()->Number() << ", "
       << ToString(session.Start()) << ".."
       << (session.IsActive() ? std::string{ "…" } : ToString(session.End()))
       << (session.IsActive() ? " — активен"
                              : session.IsPaid() ? " — оплачен" : " — НЕ оплачен (долг)");
    return os.str();
}

}  // namespace cyberclub
