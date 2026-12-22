#pragma once

#include "club_time.hpp"

#include <string>

namespace cyberclub {

class Client;
class Place;

// Бронь — резерв места на интервал времени (диаграмма классов:
// направленные ассоциации Бронь -> Место и Бронь -> Клиент, * — 1).
// Правило 3 «брони одного места не пересекаются» клуб проверяет через
// Overlaps(), правило 8 «бронь только на будущее» — при создании брони.
class Booking final {
public:
    Booking(int id, Client* client, Place* place,
            ClubTime start, ClubTime end);

    // ПересекаетсяС(бронь) {query}: интервалы [s1,e1) и [s2,e2)
    // пересекаются, когда начало каждого раньше конца другого.
    [[nodiscard]] bool Overlaps(const Booking& other) const;

    void Confirm();  // ПодтвердитьПриход
    void Close();    // Закрыть(): по брони открылся сеанс (С-2, шаг 6)

    [[nodiscard]] int Id() const;
    [[nodiscard]] Client* GetClient() const;  // ассоциация: не владеет
    [[nodiscard]] Place* GetPlace() const;    // ассоциация: не владеет
    [[nodiscard]] const ClubTime& Start() const;
    [[nodiscard]] const ClubTime& End() const;
    [[nodiscard]] bool IsConfirmed() const;
    [[nodiscard]] bool IsClosed() const;

private:
    int m_id;
    Client* m_client;  // не владеет (клиент живёт в клубе)
    Place* m_place;    // не владеет (место живёт в клубе)
    ClubTime m_start;        // {readOnly}
    ClubTime m_end;          // {readOnly}
    bool m_confirmed{ false };
    bool m_closed{ false };
};

[[nodiscard]] std::string ToString(const Booking& booking);

}  // namespace cyberclub
