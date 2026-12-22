#pragma once

#include <string>

namespace cyberclub {

class Place;

// Заявка на ремонт — класс с диаграммы. Связь «Место -> ЗаявкаНаРемонт» —
// КОМПОЗИЦИЯ 1 — 0..*: заявка рождается при поломке конкретного места
// (создаёт её сам Place в MarkBroken) и ХРАНИТСЯ В ЕГО ИСТОРИИ
// (vector<unique_ptr<RepairTicket>> внутри Place): отдельно от места
// не существует. До первой поломки заявок нет — отсюда 0..*.
class RepairTicket final {
public:
    RepairTicket(const Place* place, std::string reason);

    // Закрыть заявку можно только открытую — повторное закрытие нарушило бы
    // историю ремонта.
    void Close();

    [[nodiscard]] bool IsDone() const;   // Выполнена() {query}
    [[nodiscard]] bool IsOpen() const;
    [[nodiscard]] const Place* GetPlace() const;
    [[nodiscard]] const std::string& Reason() const;
    [[nodiscard]] int Id() const;

private:
    static int s_lastId;  // статический счётчик: один на все заявки клуба

    int m_id;
    const Place* m_place;  // не владеет: место живёт дольше заявки
    std::string m_reason;  // причина поломки
    bool m_open{ true };
};

[[nodiscard]] std::string ToString(const RepairTicket& ticket);

}  // namespace cyberclub
