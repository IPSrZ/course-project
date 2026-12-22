#pragma once

#include <string>

namespace cyberclub {

// Время предметной области (тип «Время» с диаграммы классов).
// Неизменяемый value-тип: минуты от полуночи, разбор «ЧЧ:ММ».
// Клуб работает в пределах одного дня — переход через 00:00 не моделируется.
class ClubTime final {
public:
    ClubTime() = default;
    explicit ClubTime(int minutes);            // инвариант: 0..24*60-1

    [[nodiscard]] static ClubTime Of(int hours, int minutes);
    [[nodiscard]] static ClubTime Parse(const std::string& text);  // "ЧЧ:ММ"

    [[nodiscard]] ClubTime Plus(int addedMinutes) const;
    [[nodiscard]] bool IsAfter(const ClubTime& other) const;  // строго позже
    [[nodiscard]] int Minutes() const;
    [[nodiscard]] int Minus(const ClubTime& other) const;  // длительность

private:
    int m_minutes{ 0 };
};

[[nodiscard]] std::string ToString(const ClubTime& time);  // "ЧЧ:ММ"

}  // namespace cyberclub
