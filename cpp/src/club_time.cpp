#include "club_time.hpp"

#include "club_error.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

namespace cyberclub {

ClubTime::ClubTime(int minutes)
    : m_minutes{ minutes } {
    if (minutes < 0 || minutes >= 24 * 60) {
        throw ClubError{ "время вне суток: " + std::to_string(minutes) + " мин" };
    }
}

ClubTime ClubTime::Of(int hours, int minutes) {
    return ClubTime{ hours * 60 + minutes };
}

ClubTime ClubTime::Parse(const std::string& text) {
    const auto colon = text.find(':');
    if (colon == std::string::npos) {
        throw ClubError{ "время ожидается в формате ЧЧ:ММ: " + text };
    }
    try {
        return Of(std::stoi(text.substr(0, colon)), std::stoi(text.substr(colon + 1)));
    } catch (const std::logic_error&) {  // stoi не разобрал число
        throw ClubError{ "время ожидается в формате ЧЧ:ММ: " + text };
    }
}

ClubTime ClubTime::Plus(int addedMinutes) const {
    return ClubTime{ m_minutes + addedMinutes };
}

bool ClubTime::IsAfter(const ClubTime& other) const {
    return m_minutes > other.m_minutes;
}

int ClubTime::Minutes() const {
    return m_minutes;
}

int ClubTime::Minus(const ClubTime& other) const {
    return m_minutes - other.m_minutes;
}

std::string ToString(const ClubTime& time) {
    std::ostringstream os;
    os << (time.Minutes() / 60 < 10 ? "0" : "") << time.Minutes() / 60
       << ':' << (time.Minutes() % 60 < 10 ? "0" : "") << time.Minutes() % 60;
    return os.str();
}

}  // namespace cyberclub
