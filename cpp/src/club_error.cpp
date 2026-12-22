#include "club_error.hpp"

namespace cyberclub {

InvalidDurationError::InvalidDurationError(int minutes)
    : ClubError{ "недопустимая длительность: " + std::to_string(minutes)
                 + " мин (правило 5: длительность должна быть > 0)" } {
}

AlreadyBookedError::AlreadyBookedError(int placeNumber, const std::string& details)
    : ClubError{ "место №" + std::to_string(placeNumber)
                 + ": бронь невозможна — " + details } {
}

NotBookedError::NotBookedError(int bookingId)
    : ClubError{ "брони нет: №" + std::to_string(bookingId) + " — подтверждать нечего" } {
}

}  // namespace cyberclub
