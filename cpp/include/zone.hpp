#pragma once

#include <string>
#include <vector>

namespace cyberclub {

class Place;

// Зона — часть зала одного класса (основная, VIP, зона приставок).
// Связь «Зона — Место» — АГРЕГАЦИЯ 1 — 1..*: место можно перенести в другую
// зону, и расформирование зоны места не уничтожает — место живёт дольше
// зоны, поэтому ЗОНА ХРАНИТ НЕ ВЛАДЕЮЩИЕ УКАЗАТЕЛИ, а владеет клубом.
// У зоны свой уровень комфорта: чем он выше, тем дороже игра.
class Zone final {
public:
    Zone(std::string name, int comfort);

    // Регистрация места (место само вызовет AddPlace из конструктора).
    void AddPlace(Place* place);

    // НайтиСвободноеМесто() : Место [0..1] {query}. «Не нашли» — нормальный
    // результат (nullptr), не ошибка: клуб сообщит отказ и предложит бронь.
    [[nodiscard]] Place* FindFreePlace();

    [[nodiscard]] const std::string& Name() const;
    [[nodiscard]] int Comfort() const;
    [[nodiscard]] const std::vector<Place*>& Places() const;

private:
    std::string m_name;
    int m_comfort;
    std::vector<Place*> m_places;  // агрегация: НЕ владеет местами
};

[[nodiscard]] std::string ToString(const Zone& zone);

}  // namespace cyberclub
