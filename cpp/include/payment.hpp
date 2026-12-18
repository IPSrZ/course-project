#pragma once

#include <string>
#include <variant>

#include "money.hpp"

namespace cyberclub {

// LR7: a value that is ONE OF several types — std::variant.
// Structs (aggregates): all fields public by design, no invariants to
// protect, so no encapsulation is broken here.
struct CashPayment {
    Money cash;  // the guest pays cash at the desk
};

struct CardPayment {
    std::string cardMask;  // "4276 **** **** 0042"
    Money charged;
};

struct DebtPayment {
    std::string visitor;  // a club regular: the amount is written off the deposit
    Money writtenOff;
};

// One payment = one of the three alternatives at any moment.
using Payment = std::variant<CashPayment, CardPayment, DebtPayment>;

// Handles every alternative via std::visit + a GENERIC lambda (see .cpp)
// and returns the amount the club actually receives.
[[nodiscard]] Money ProcessPayment(const Payment& payment);

}  // namespace cyberclub
