#pragma once

#include "club_time.hpp"
#include "money.hpp"
#include "payment.hpp"

#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace cyberclub {

class Booking;
class Client;
class Place;
class RepairTicket;
class Session;
class Zone;

// Киберклуб — владелец фонда и зон (композиции 1 — 1..*), открывает и
// закрывает сеансы по правилам. Операции с диаграммы классов задания 3:
// FindClient (НайтиКлиента), FindPlaceInZone (ПодобратьМесто),
// OpenSession (ОткрытьСеанс), TakePayment (ВнестиОплату),
// RegisterBreakdown (ЗарегистрироватьПоломку).
// Владение: зоны, места, клиенты, сеансы и брони принадлежат клубу —
// хранятся в vector<unique_ptr> и умирают вместе с клубом. Лист ожидания —
// deque (аналог std::list из ЛР7: быстрые вставка/удаление с концов),
// выручка — map (ключи всегда отсортированы).
class Club final {
public:
    explicit Club(std::string name);

    Club(const Club&) = delete;              // клуб один, копировать нельзя
    Club& operator=(const Club&) = delete;

    // --- время (часы клуба: время движется, когда администратор переводит) --

    [[nodiscard]] const ClubTime& Now() const;
    void AdvanceMinutes(int minutes);  // правило 5: только вперёд и на > 0

    // --- структура клуба --------------------------------------------------

    void AddZone(std::unique_ptr<Zone> zone);
    void AddPlace(std::unique_ptr<Place> place);
    [[nodiscard]] Zone* FindZone(const std::string& zoneName) const;
    [[nodiscard]] Place* FindPlace(int number) const;
    [[nodiscard]] std::vector<Zone*> AllZones() const;      // не владеющие указатели

    // --- картотека (UC «Вести картотеку клиентов») -------------------------

    // Повторный завод не создаёт дубль: картотека хранит клиента один раз.
    Client& RegisterClient(const std::string& name);
    [[nodiscard]] Client* FindClient(const std::string& name) const;
    [[nodiscard]] std::size_t ClientCount() const;

    // ПодобратьМесто(зона) : Место [0..1] {query} — клуб делегирует зоне.
    [[nodiscard]] Place* FindPlaceInZone(const std::string& zoneName) const;

    // --- сеансы -------------------------------------------------------------

    // ОткрытьСеанс(клиент, место, минуты): правила 1, 2, 5; «include»
    // «Рассчитать оплату по тарифу» — предварительный расчёт клиенту.
    Session& OpenSession(Client* client, Place* place, int plannedMinutes);
    [[nodiscard]] Session* FindSession(int id) const;
    [[nodiscard]] std::vector<Session*> ActiveSessions() const;

    // Завершить сеанс (UC-3): факт. время, освобождение места; возвращает
    // сумму к оплате.
    [[nodiscard]] Money FinishSession(Session* session);

    // ВнестиОплату(сеанс, способ): приём оплаты в выручку; не удалось —
    // сеанс остаётся неоплаченным: это долг (UC-3, расширение 4a).
    [[nodiscard]] Money TakePayment(Session* session, const Payment& payment);

    // Удержать стоимость повреждения («extend» UC-3): система РАСЧИТЫВАЕТ
    // сумму (час простоя по тарифу места) и удерживает из баланса (3a3).
    [[nodiscard]] Money ChargeDamage(Place* place, Client* client);

    [[nodiscard]] std::vector<const Session*> UnpaidSessions() const;

    // --- поломки и ремонт (UC-5 и UC «Выполнить ремонт места») ---------------

    RepairTicket& RegisterBreakdown(Place* place, const std::string& reason);
    void SendToRepair(Place* place);
    void FinishRepair(Place* place);

    // --- брони (UC «Забронировать место», С-2) --------------------------------

    Booking& Book(Client* client, Place* place, ClubTime start, ClubTime end);
    Session& ConfirmArrival(int bookingId);  // шаги 5–6 С-2
    [[nodiscard]] Booking* FindBooking(int id) const;

    // --- лист ожидания (deque) ----------------------------------------------

    void AddToWaitingList(const std::string& guest);
    bool RemoveFromWaitingList(const std::string& guest);
    [[nodiscard]] const std::deque<std::string>& WaitingList() const;
    void SetWaitingListHook(std::function<void(const std::string&)> hook);

    // --- выручка и отчёты ------------------------------------------------------

    [[nodiscard]] const std::map<std::string, Money>& Revenue() const;
    [[nodiscard]] Money TotalRevenue() const;
    [[nodiscard]] const std::map<std::string, Money>& UncollectedCharges() const;

    void PrintZones() const;
    void PrintClients() const;
    void PrintSessions() const;
    void PrintBookings() const;
    void PrintTickets() const;

    [[nodiscard]] const std::string& Title() const;

private:
    // Правило 2: у клиента не более одного активного сеанса — поиск активного.
    [[nodiscard]] Session* ActiveSessionOf(const Client* client) const;
    std::string m_name;                               // название {readOnly}

    std::vector<std::unique_ptr<Zone>> m_zones;       // композиция 1 — 1..*
    std::vector<std::unique_ptr<Place>> m_places;     // клуб владеет фондом
    std::vector<std::unique_ptr<Client>> m_clients;   // картотека
    std::vector<std::unique_ptr<Session>> m_sessions;
    std::vector<std::unique_ptr<Booking>> m_bookings;
    std::deque<std::string> m_waitingList;
    std::map<std::string, Money> m_revenueByZone;      // ключи отсортированы
    std::map<std::string, Money> m_uncollectedCharges;

    ClubTime m_now{ ClubTime::Of(10, 0) };             // «часы клуба»
    int m_nextSessionId{ 1 };
    int m_nextBookingId{ 1 };

    // ЛР7: поведение объекта в ПОЛЕ (аналог std::function из Java/C++ лаб):
    // реакция на добавление в лист ожидания подменяется без изменения класса.
    std::function<void(const std::string&)> m_waitingListHook;
};

}  // namespace cyberclub
