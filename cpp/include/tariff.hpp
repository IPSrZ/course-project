#pragma once

#include "money.hpp"

#include <string>

namespace cyberclub {

// Тариф — абстрактный класс с диаграммы классов: «правило расчёта стоимости
// сеанса». Ставка {readOnly}: поле const после создания. Операция
// Cost(minutes) ЧИСТО ВИРТУАЛЬНАЯ: наследники реализуют её по-разному,
// и в этом повод для наследования:
//   PerMinuteTariff — пропорционально минутам,
//   HourlyTariff    — с округлением времени вверх до целого часа.
class Tariff {
public:
    explicit Tariff(Money rate);
    virtual ~Tariff() noexcept = default;

    // Копирование тарифа не нужно: тариф — общий справочник, на который
    // места ссылаются (агрегация). Запрещаем во избежание срезки.
    Tariff(const Tariff&) = delete;
    Tariff& operator=(const Tariff&) = delete;

    [[nodiscard]] const Money& Rate() const;

    // Правило 5 (общее для всех наследников): длительность > 0.
    [[nodiscard]] int CheckedMinutes(int minutes) const;

    [[nodiscard]] virtual Money Cost(int minutes) const = 0;
    [[nodiscard]] virtual std::string Name() const = 0;

protected:
    Money m_rate;
};

// Поминутный тариф: стоимость растёт пропорционально минутам игры.
class PerMinuteTariff final : public Tariff {
public:
    explicit PerMinuteTariff(Money perMinute);

    [[nodiscard]] Money Cost(int minutes) const override;
    [[nodiscard]] std::string Name() const override;
};

// Почасовой тариф: время округляется ВВЕРХ до целого часа (тарифная
// практика киберклубов из описания предметной области).
class HourlyTariff final : public Tariff {
public:
    explicit HourlyTariff(Money perHour);

    [[nodiscard]] Money Cost(int minutes) const override;
    [[nodiscard]] std::string Name() const override;
};

}  // namespace cyberclub
