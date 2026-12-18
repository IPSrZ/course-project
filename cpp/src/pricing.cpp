#include "pricing.hpp"

namespace cyberclub {

// (minutes * rate + 59) / 60: integer math, rounded up to a whole minute.
int PerMinuteBilling::SessionCost(int hourlyRate, int minutes) const {
    return (minutes * hourlyRate + 59) / 60;
}

std::string PerMinuteBilling::Name() const {
    return "per-minute billing";
}

// (minutes + 59) / 60 hours * rate: rounded up to a whole hour.
int HourlyRoundedBilling::SessionCost(int hourlyRate, int minutes) const {
    return ((minutes + 59) / 60) * hourlyRate;
}

std::string HourlyRoundedBilling::Name() const {
    return "hourly billing (rounded up)";
}

FixedRateBilling::FixedRateBilling(int flatPrice)
    : m_flatPrice{ flatPrice } {}

int FixedRateBilling::SessionCost(int, int) const {
    return m_flatPrice;  // duration is ignored: the price is flat
}

std::string FixedRateBilling::Name() const {
    return "flat-rate billing";
}

}  // namespace cyberclub
