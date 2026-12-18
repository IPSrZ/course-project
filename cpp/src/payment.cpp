#include "payment.hpp"

#include <iostream>
#include <type_traits>
#include <utility>
#include <variant>

namespace cyberclub {

Money ProcessPayment(const Payment& payment) {
    // LR7: the GENERIC lambda (parameter auto) accepts any alternative of
    // the variant; inside, the concrete type is obtained via decltype and
    // the branch is chosen by if constexpr — at COMPILE time. One lambda
    // body serves all three types.
    return std::visit([](const auto& alternative) -> Money {
        using Alt = std::decay_t<decltype(alternative)>;
        if constexpr (std::same_as<Alt, CashPayment>) {
            std::cout << "  [pay] cash: " << alternative.cash << "\n";
            return alternative.cash;
        } else if constexpr (std::same_as<Alt, CardPayment>) {
            std::cout << "  [pay] card " << alternative.cardMask << ": "
                      << alternative.charged << "\n";
            return alternative.charged;
        } else {  // DebtPayment — the last remaining alternative
            std::cout << "  [pay] debt write-off for " << alternative.visitor << ": "
                      << alternative.writtenOff << "\n";
            return alternative.writtenOff;
        }
    }, payment);
}

}  // namespace cyberclub
