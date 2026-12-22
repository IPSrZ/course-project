#pragma once

#include "club_time.hpp"
#include "money.hpp"

#include <string>

namespace cyberclub {

class Client;
class Place;

// Сеанс — период игры одного клиента на одном месте (диаграмма классов:
// направленные ассоциации Сеанс -> Клиент и Сеанс -> Место, * — 1).
// Ведёт сеанс от открытия до завершения; оплату считает по тарифу МЕСТА
// (правило 6), делегируя расчёт полиморфному тарифу. Сеанс НЕ владеет
// ни клиентом, ни местом — хранит не владеющие указатели (ассоциация).
class Session final {
public:
    Session(int id, Client* client, Place* place, ClubTime start);

    // Завершить(момент): момент обязан быть СТРОГО позже начала,
    // иначе получилась бы нулевая/отрицательная длительность (правило 5).
    void Finish(ClubTime moment);

    // Длительность() {query}: целое число минут, больше нуля (правило 5).
    [[nodiscard]] int DurationMinutes() const;

    // Стоимость() {query}: сеанс не знает, поминутный тариф у места или
    // почасовой, — вызывает виртуальный Cost тарифа (полиморфизм).
    [[nodiscard]] Money Cost() const;

    void MarkPaid();

    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsPaid() const;
    [[nodiscard]] int Id() const;
    // Ассоциации не владеющие: клиент и место принадлежат клубу, сеанс
    // лишь хранит ссылки на них (указатели НЕ const — клуб через сеанс
    // принимает оплату и освобождает место).
    [[nodiscard]] Client* GetClient() const;
    [[nodiscard]] Place* GetPlace() const;
    [[nodiscard]] const ClubTime& Start() const;
    [[nodiscard]] const ClubTime& End() const;

private:
    int m_id;
    Client* m_client;  // ассоциация * — 1: не владеет (клиент живёт в клубе)
    Place* m_place;    // ассоциация * — 1: не владеет (место живёт в клубе)
    ClubTime m_start;        // начало {readOnly}
    ClubTime m_end{};        // конец: заполняется при завершении
    bool m_active{ true };
    bool m_paid{ false };    // неоплаченный завершённый сеанс = долг
};

[[nodiscard]] std::string ToString(const Session& session);

}  // namespace cyberclub
