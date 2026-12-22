#include "money.hpp"

#include <ostream>
#include <sstream>

namespace cyberclub {

Money::Money(int rubles, int kopecks)
    : m_rubles{ rubles }, m_kopecks{ kopecks } {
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
    Normalize();
    return *this;
}

Money& Money::operator*=(int factor) {
    m_rubles *= factor;
    m_kopecks *= factor;
    Normalize();
    return *this;
}

Money Money::Negate() const {
    return Money{ -m_rubles, -m_kopecks };
}

std::ostream& operator<<(std::ostream& os, const Money& money) {
    os << ToString(money);
    return os;
}

void Money::Normalize() {
    const int total = m_rubles * 100 + m_kopecks;
    m_rubles = total / 100;
    m_kopecks = total % 100;
    if (m_kopecks < 0) {  // целочисленное деление округляет к нулю:
        m_kopecks += 100;  // -50 коп правильно превращаются в -1 руб +50 коп
        m_rubles -= 1;
    }
}

Money operator+(Money lhs, const Money& rhs) {
    lhs += rhs;
    return lhs;
}

Money operator*(Money money, int factor) {
    money *= factor;
    return money;
}

std::string ToString(const Money& money) {
    std::ostringstream os;
    const int total = money.Rubles() * 100 + money.Kopecks();
    os << (total < 0 ? "-" : "")
       << (money.Rubles() < 0 ? -money.Rubles() : money.Rubles())
       << " руб " << (money.Kopecks() < 10 ? "0" : "") << money.Kopecks() << " коп";
    return os.str();
}

}  // namespace cyberclub
