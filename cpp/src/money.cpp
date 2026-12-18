#include "money.hpp"

#include <ostream>

namespace cyberclub {

Money::Money(int rubles, int kopecks)
    : m_rubles{ rubles }
    , m_kopecks{ kopecks } {
    Normalize();
}

Money Money::OfRubles(int rubles) {
    return Money{ rubles, 0 };
}

int Money::Rubles() const {
    return m_rubles;
}

int Money::Kopecks() const {
    return m_kopecks;
}

Money& Money::operator+=(const Money& other) {
    m_rubles += other.m_rubles;
    m_kopecks += other.m_kopecks;
    Normalize();  // keep the canonical form after every change
    return *this;  // returns *this: a += b += c works
}

Money& Money::operator*=(int factor) {
    m_rubles *= factor;
    m_kopecks *= factor;
    Normalize();
    return *this;
}

void Money::Normalize() {
    const int total = m_rubles * 100 + m_kopecks;
    m_rubles = total / 100;
    m_kopecks = total % 100;
    if (m_kopecks < 0) {  // integer division truncates toward zero:
        m_kopecks += 100;  // -50 kop must become -1 rub + 50 kop
        --m_rubles;
    }
}

Money operator+(Money lhs, const Money& rhs) {
    lhs += rhs;  // reuse: + is defined through +=
    return lhs;
}

Money operator*(Money money, int factor) {
    money *= factor;  // reuse: * is defined through *=
    return money;
}

std::ostream& operator<<(std::ostream& os, const Money& money) {
    if (money.m_rubles < 0) {  // FRIEND: reads the private fields directly
        return os << "-" << -money.m_rubles << " rub " << (money.m_kopecks < 10 ? "0" : "")
                  << money.m_kopecks << " kop";
    }
    return os << money.m_rubles << " rub " << (money.m_kopecks < 10 ? "0" : "")
              << money.m_kopecks << " kop";
}

}  // namespace cyberclub
