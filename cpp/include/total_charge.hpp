#pragma once

#include <concepts>

#include "money.hpp"

namespace cyberclub {

// LR6: concept — a NAMED requirement to the type, checked at compile time.
// T is usable here only if it can compute a session cost: ChargeFor(int),
// const-callable, returning int (the same rule the base class implements).
template <typename T>
concept Priced = requires(const T& unit, int minutes) {
    { unit.ChargeFor(minutes) } -> std::same_as<int>;
};

// LR6: template FUNCTION (not a member of any class): computes the total
// cost of several equal sessions. Works with any type satisfying Priced —
// the concrete type is chosen at COMPILE time (static polymorphism).
template <Priced T>
[[nodiscard]] Money TotalCharge(const T& unit, int minutes, int visits) {
    return Money::OfRubles(unit.ChargeFor(minutes)) * visits;
}

// LR6: a call with an unsuitable type does NOT compile — the concept is
// checked by the compiler, not by a comment and not by static_assert:
//
//   TotalCharge(42, 90, 3);        // int has no ChargeFor -> constraint failure
//   TotalCharge(Club{}, 90, 3);    // Club has no ChargeFor -> constraint failure
//
}  // namespace cyberclub
