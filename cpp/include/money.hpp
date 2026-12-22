#pragma once

#include <iosfwd>
#include <string>
#include <string>

namespace cyberclub {

// Деньги (Деньги с диаграммы классов). ЛР6: класс, для которого «арифметика»
// имеет смысл. Каноничная форма: копейки всегда 0..99 (Normalize), поэтому
// дефолтные == и <=> сравнивают ровно то, что человек называет суммой.
class Money final {
public:
    Money() = default;
    Money(int rubles, int kopecks);

    // Фабрика: целое число рублей.
    [[nodiscard]] static Money OfRubles(int rubles);

    [[nodiscard]] int Rubles() const;
    [[nodiscard]] int Kopecks() const;

    // C++20: один дефолтный operator<=> генерирует <, <=, >, >=,
    // а == объявлен отдельно и тоже дефолтный.
    bool operator==(const Money&) const = default;
    auto operator<=>(const Money&) const = default;

    // Составные присваивания — члены: меняют *this и возвращают его.
    Money& operator+=(const Money& other);
    Money& operator*=(int factor);

    // Курсовой проект: обратная сумма — вычитание выражается как
    // lhs + rhs.Negate() (сдача на кассе, списание с баланса).
    [[nodiscard]] Money Negate() const;

    // ЛР6: дружественный оператор вывода — не член (поток стоит слева),
    // но класс даёт ему доступ к закрытым полям.
    friend std::ostream& operator<<(std::ostream& os, const Money& money);

private:
    int m_rubles{ 0 };
    int m_kopecks{ 0 };  // канонично: всегда 0..99

    void Normalize();  // 2 руб 150 коп -> 3 руб 50 коп
};

// Арифметика как СВОБОДНЫЕ функции через составные версии:
// доступа к полям не требуется — ни члены, ни друзья не нужны.
[[nodiscard]] Money operator+(Money lhs, const Money& rhs);
[[nodiscard]] Money operator*(Money money, int factor);

// Строковая форма «600 руб 00 коп» — для сообщений и тарифных имён.
[[nodiscard]] std::string ToString(const Money& money);

}  // namespace cyberclub
