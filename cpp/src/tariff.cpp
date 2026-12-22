#include "tariff.hpp"

#include "club_error.hpp"

namespace cyberclub {

Tariff::Tariff(Money rate)
    : m_rate{ rate } {
}

const Money& Tariff::Rate() const {
    return m_rate;
}

int Tariff::CheckedMinutes(int minutes) const {
    if (minutes <= 0) {
        throw InvalidDurationError{ minutes };
    }
    return minutes;
}

// --- Поминутный: пропорционально минутам ------------------------------------

PerMinuteTariff::PerMinuteTariff(Money perMinute)
    : Tariff{ perMinute } {
}

Money PerMinuteTariff::Cost(int minutes) const {
    return m_rate * CheckedMinutes(minutes);
}

std::string PerMinuteTariff::Name() const {
    return "поминутный (" + ToString(m_rate) + " за минуту)";
}

// --- Почасовой: округление времени ВВЕРХ до целого часа ----------------------

HourlyTariff::HourlyTariff(Money perHour)
    : Tariff{ perHour } {
}

Money HourlyTariff::Cost(int minutes) const {
    const int hours = (CheckedMinutes(minutes) + 59) / 60;  // ceil
    return m_rate * hours;
}

std::string HourlyTariff::Name() const {
    return "почасовой (" + ToString(m_rate) + " за час, округление вверх)";
}

}  // namespace cyberclub
