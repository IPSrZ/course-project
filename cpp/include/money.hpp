#pragma once

#include <iosfwd>

namespace cyberclub {

// LR6: money amount — the class arithmetic operators are made for.
// Canonical form: kopecks are always kept in 0..99 (Normalize), so the
// defaulted == and <=> compare exactly what a human would call "the sum".
class Money final {
public:
    Money() = default;
    Money(int rubles, int kopecks);

    // Factory: a whole number of rubles.
    [[nodiscard]] static Money OfRubles(int rubles);

    [[nodiscard]] int Rubles() const;
    [[nodiscard]] int Kopecks() const;

    // C++20: one defaulted operator<=> also generates <, <=, >, >=
    // and lets == be defaulted separately. Written ONCE — works everywhere.
    bool operator==(const Money&) const = default;
    auto operator<=>(const Money&) const = default;

    // Compound assignments are members: they change *this and return it.
    Money& operator+=(const Money& other);
    Money& operator*=(int factor);

    // LR6: FRIEND declaration. The output operator is not a member (the
    // stream stands on the left of <<), but the class grants it access to
    // the private fields below.
    friend std::ostream& operator<<(std::ostream& os, const Money& money);

private:
    int m_rubles{ 0 };
    int m_kopecks{ 0 };  // canonical: always 0..99

    void Normalize();  // 2 rub 150 kop -> 3 rub 50 kop
};

// Arithmetic as FREE functions, written through the compound versions:
// they need no access to the fields, so they are not members and not friends.
[[nodiscard]] Money operator+(Money lhs, const Money& rhs);
[[nodiscard]] Money operator*(Money money, int factor);

}  // namespace cyberclub
