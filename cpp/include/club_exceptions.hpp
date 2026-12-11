#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace cyberclub {

// LR5: domain exceptions. runtime_error — violations possible in a working
// club (the unit is already booked, there is no booking to cancel);
// logic_error — violations a correct program must never produce (negative
// duration, use of a moved-out object).
class ClubError : public std::runtime_error {
public:
    explicit ClubError(const std::string& message)
        : std::runtime_error{ message } {}
};

// Booking a unit that is already booked by someone.
class AlreadyBookedError final : public ClubError {
public:
    AlreadyBookedError(std::string_view title, std::string_view holder)
        : ClubError{ "already booked \"" + std::string(title) + "\" (held by "
                     + std::string(holder) + ")" } {}
};

// Cancelling a booking that does not exist.
class NotBookedError final : public ClubError {
public:
    explicit NotBookedError(std::string_view title)
        : ClubError{ "no booking on \"" + std::string(title) + "\" — nothing to cancel" } {}
};

// Negative session duration: a correct program never passes it.
class InvalidDurationError final : public std::logic_error {
public:
    explicit InvalidDurationError(int minutes)
        : std::logic_error{ "invalid session duration: " + std::to_string(minutes)
                            + " min (must be >= 0)" } {}
};

}  // namespace cyberclub
