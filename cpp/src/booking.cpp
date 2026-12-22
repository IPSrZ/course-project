#include "booking.hpp"

#include "client.hpp"
#include "club_error.hpp"
#include "place.hpp"

#include <sstream>
#include <string>
#include <utility>

namespace cyberclub {

Booking::Booking(int id, Client* client, Place* place,
                 ClubTime start, ClubTime end)
    : m_id{ id }, m_client{ client }, m_place{ place }, m_start{ start }, m_end{ end } {
    if (!m_end.IsAfter(m_start)) {  // интервал пустой или «наоборот»
        throw InvalidDurationError{ m_end.Minus(m_start) };
    }
}

bool Booking::Overlaps(const Booking& other) const {
    return m_start.Minutes() < other.m_end.Minutes()
           && other.m_start.Minutes() < m_end.Minutes();
}

void Booking::Confirm() {
    if (m_closed) {
        throw ClubError{ "бронь №" + std::to_string(m_id) + " уже закрыта" };
    }
    if (m_confirmed) {
        throw ClubError{ "приход по брони №" + std::to_string(m_id) + " уже подтверждён" };
    }
    m_confirmed = true;
}

void Booking::Close() {
    if (m_closed) {
        throw ClubError{ "бронь №" + std::to_string(m_id) + " уже закрыта" };
    }
    m_closed = true;
}

int Booking::Id() const {
    return m_id;
}

Client* Booking::GetClient() const {
    return m_client;
}

Place* Booking::GetPlace() const {
    return m_place;
}

const ClubTime& Booking::Start() const {
    return m_start;
}

const ClubTime& Booking::End() const {
    return m_end;
}

bool Booking::IsConfirmed() const {
    return m_confirmed;
}

bool Booking::IsClosed() const {
    return m_closed;
}

std::string ToString(const Booking& booking) {
    std::ostringstream os;
    os << "Бронь №" << booking.Id() << ": " << booking.GetClient()->Name()
       << ", место №" << booking.GetPlace()->Number() << ", "
       << ToString(booking.Start()) << "–" << ToString(booking.End())
       << (booking.IsClosed() ? " — закрыта"
                              : booking.IsConfirmed() ? " — подтверждена" : " — ожидает");
    return os.str();
}

}  // namespace cyberclub
