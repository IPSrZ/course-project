#pragma once

#include <string_view>

namespace cyberclub {

// LR5: interface (contract) "can be booked in advance via the club app".
// Name follows the I* mask. Only pure virtual methods and a virtual dtor,
// no fields: an interface holds no state. A class that inherits IBookable
// promises to implement the whole contract.
class IBookable {
public:
    virtual ~IBookable() = default;  // virtual: deletion via IBookable* is safe

    // Book the unit for a visitor. Violates the rule "already booked" -> throws.
    virtual void BookFor(std::string_view visitor) = 0;

    // Release the booking. Violates the rule "nothing to cancel" -> throws.
    virtual void CancelBooking() = 0;

    // Is the unit booked right now?
    [[nodiscard]] virtual bool IsBooked() const = 0;
};

}  // namespace cyberclub
