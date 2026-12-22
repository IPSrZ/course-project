#pragma once

#include "hardware.hpp"
#include "money.hpp"
#include "place_state.hpp"

#include <memory>
#include <string>
#include <vector>

namespace cyberclub {

class Place;
class RepairTicket;
class Session;
class Tariff;
class Zone;

// Место — центральный класс модели: игровой компьютер с периферией, за
// которым закреплены ровно одна зона и ровно один тариф.
// Связи (диаграмма классов задания 3) и их воплощение в C++:
//   Зона — Место ........... агрегация 1 — 1..*: указатель на зону НЕ владеет;
//   Место -> Тариф ......... направленная ассоциация * — 1: не владеет;
//   Место -> Периферия ..... композиция 1 — 1..*: vector<Hardware> ПО ЗНАЧЕНИЮ
//                   (кратность проверяется в конструкторе);
//   Место -> ЗаявкаНаРемонт  композиция 1 — 0..*: vector<unique_ptr<Ticket>>,
//                   заявки место СОЗДАЁТ и ХРАНИТ (умный указатель удаляет сам).
// Жизненный цикл ведёт перечисление PlaceState.
class Place final {
public:
    Place(int number, Zone* zone, const Tariff* tariff,
          std::vector<Hardware> peripherals);

    Place(const Place&) = delete;              // фонд клуба не копируют
    Place& operator=(const Place&) = delete;

    // --- запросы {query} ------------------------------------------------

    // Свободно() : bool {query}. Истинно ТОЛЬКО для состояния «Свободно»:
    // сломанное и «в ремонте» место клиентов не получает (правила 1 и 4).
    [[nodiscard]] bool IsFree() const;

    [[nodiscard]] int Number() const;
    [[nodiscard]] PlaceState State() const;
    [[nodiscard]] const Zone* GetZone() const;
    [[nodiscard]] const Tariff* GetTariff() const;
    // Активный сеанс (0..1); клуб через него досрочно завершает игру.
    [[nodiscard]] Session* CurrentSession() const;
    [[nodiscard]] RepairTicket* OpenTicket() const;

    // История заявок (композиция): место отдаёт список, но защищает его —
    // копирование списка заявок запрещено, доступ только для чтения.
    [[nodiscard]] const std::vector<std::unique_ptr<RepairTicket>>& Tickets() const;

    // --- жизненный цикл: события диаграммы состояний ----------------------

    // Занять(сеанс): «Свободно» -> «Занято» (вызывает Club::OpenSession
    // после проверок правил).
    void Take(Session* session);

    // Освободить(): «Занято» -> «Свободно» — сеанс завершён.
    void Release();

    // ОтметитьСломанным(причина): -> «Сломано», рождается заявка
    // (композиция: часть создаёт целое). Правило 7: место с активным сеансом
    // ломать нельзя. Повторная регистрация отклоняется (UC-5, *a).
    [[nodiscard]] RepairTicket* MarkBroken(const std::string& reason);

    // ОтправитьВРемонт(): «Сломано» -> «В ремонте» — заявку забрал техник.
    void SendToRepair();

    // ЗавершитьРемонт(): «В ремонте» -> «Свободно» — техник выполнил ремонт.
    void FinishRepair();

    [[nodiscard]] std::string Describe() const;

private:
    int m_number;                              // номер {readOnly}
    Zone* m_zone;                              // агрегация: не владеет
    const Tariff* m_tariff;                    // ассоциация * — 1: не владеет
    std::vector<Hardware> m_peripherals;       // композиция 1 — 1..*
    std::vector<std::unique_ptr<RepairTicket>> m_repairTickets;  // 1 — 0..*
    PlaceState m_state{ PlaceState::Free };    // состояние = Свободно
    Session* m_currentSession{ nullptr };      // активный сеанс (0..1)
};

}  // namespace cyberclub
