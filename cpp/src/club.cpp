#include "club.hpp"

#include "booking.hpp"
#include "client.hpp"
#include "club_error.hpp"
#include "place.hpp"
#include "repair_ticket.hpp"
#include "session.hpp"
#include "tariff.hpp"
#include "zone.hpp"

#include <algorithm>
#include <iostream>
#include <ostream>
#include <utility>

namespace cyberclub {

Club::Club(std::string name)
    : m_name{ std::move(name) } {
    // ЛР7: поведение в поле — лямбда записана прямо при создании клуба и
    // заменяется методом SetWaitingListHook без изменения класса.
    m_waitingListHook = [](const std::string& guest) {
        std::cout << "  [уведомление] " << guest << " добавлен в лист ожидания\n";
    };
}

// --- время -------------------------------------------------------------------

const ClubTime& Club::Now() const {
    return m_now;
}

void Club::AdvanceMinutes(int minutes) {
    if (minutes <= 0) {
        throw InvalidDurationError{ minutes };
    }
    m_now = m_now.Plus(minutes);
}

// --- структура клуба -----------------------------------------------------------

void Club::AddZone(std::unique_ptr<Zone> zone) {
    m_zones.push_back(std::move(zone));
}

void Club::AddPlace(std::unique_ptr<Place> place) {
    m_places.push_back(std::move(place));
}

Zone* Club::FindZone(const std::string& zoneName) const {
    for (const auto& zone : m_zones) {
        if (zone->Name() == zoneName) {
            return zone.get();
        }
    }
    return nullptr;  // «не нашли» — нормальный результат, не ошибка
}

Place* Club::FindPlace(int number) const {
    for (const auto& place : m_places) {
        if (place->Number() == number) {
            return place.get();
        }
    }
    return nullptr;
}

std::vector<Zone*> Club::AllZones() const {
    std::vector<Zone*> zones;
    zones.reserve(m_zones.size());
    for (const auto& zone : m_zones) {
        zones.push_back(zone.get());
    }
    return zones;
}

// --- картотека ------------------------------------------------------------------

Client& Club::RegisterClient(const std::string& name) {
    if (Client* existing = FindClient(name)) {
        return *existing;  // повторный завод не создаёт дубль
    }
    auto client = std::make_unique<Client>(name);
    Client& ref = *client;
    m_clients.push_back(std::move(client));
    std::cout << "  [картотека] заведён клиент: " << ToString(ref) << '\n';
    return ref;
}

Client* Club::FindClient(const std::string& name) const {
    for (const auto& client : m_clients) {
        if (client->Name() == name) {
            return client.get();
        }
    }
    return nullptr;
}

std::size_t Club::ClientCount() const {
    return m_clients.size();
}

Place* Club::FindPlaceInZone(const std::string& zoneName) const {
    // ПодобратьМесто делегирует зоне (внутри — НайтиСвободноеМесто)
    Zone* zone = FindZone(zoneName);
    return zone == nullptr ? nullptr : zone->FindFreePlace();
}

Session* Club::FindSession(int id) const {
    for (const auto& session : m_sessions) {
        if (session->Id() == id) {
            return session.get();
        }
    }
    return nullptr;
}

std::vector<Session*> Club::ActiveSessions() const {
    std::vector<Session*> active;
    for (const auto& session : m_sessions) {
        if (session->IsActive()) {
            active.push_back(session.get());
        }
    }
    return active;
}

// --- сеансы ------------------------------------------------------------------------

Session& Club::OpenSession(Client* client, Place* place, int plannedMinutes) {
    if (client == nullptr || FindClient(client->Name()) == nullptr) {
        throw ClubError{ "клиента нет в картотеке — сначала завести (UC-1, расширение 1a)" };
    }
    if (place == nullptr) {
        throw ClubError{ "место не найдено" };
    }
    if (plannedMinutes <= 0) {
        throw InvalidDurationError{ plannedMinutes };  // правило 5
    }
    if (ActiveSessionOf(client) != nullptr) {
        throw ClubError{ "у клиента «" + client->Name()
                         + "» уже есть активный сеанс (правило 2)" };
    }
    if (!place->IsFree()) {
        throw ClubError{ "место №" + std::to_string(place->Number()) + " недоступно: "
                         + ToString(place->State()) + " (правила 1 и 4)" };
    }
    // «include» «Рассчитать оплату по тарифу»: предварительный расчёт
    // клиенту (полиморфный вызов тарифа места)
    const Money estimate = place->GetTariff()->Cost(plannedMinutes);
    std::cout << "  [тариф] предварительный расчёт за " << plannedMinutes
              << " мин: " << estimate << '\n';
    auto session = std::make_unique<Session>(m_nextSessionId++, client, place, m_now);
    Session& ref = *session;
    m_sessions.push_back(std::move(session));
    place->Take(&ref);  // «Свободно» -> «Занято»
    std::cout << "  [сеанс] №" << ref.Id() << " открыт: " << client->Name()
              << " на месте №" << place->Number() << " с " << ToString(m_now) << '\n';
    return ref;
}

Session* Club::ActiveSessionOf(const Client* client) const {
    for (const auto& session : m_sessions) {
        if (session->IsActive() && session->GetClient() == client) {
            return session.get();
        }
    }
    return nullptr;
}

Money Club::FinishSession(Session* session) {
    if (session == nullptr) {
        throw ClubError{ "сеанс не найден в клубе" };
    }
    session->Finish(m_now);       // правило 5: момент строго позже начала
    session->GetPlace()->Release();  // «Занято» -> «Свободно»
    const Money amount = session->Cost();
    std::cout << "  [сеанс] №" << session->Id() << " завершён: "
              << ToString(session->Start()) << ".." << ToString(m_now)
              << ", длительность " << session->DurationMinutes()
              << " мин, к оплате " << amount << '\n';
    return amount;
}

Money Club::TakePayment(Session* session, const Payment& payment) {
    if (session == nullptr) {
        throw ClubError{ "сеанс не найден в клубе" };
    }
    if (session->IsActive()) {
        throw ClubError{ "сеанс №" + std::to_string(session->Id())
                         + " ещё активен — сначала завершить" };
    }
    if (session->IsPaid()) {
        throw ClubError{ "сеанс №" + std::to_string(session->Id()) + " уже оплачен" };
    }
    const Money amount = session->Cost();
    try {
        const Money received = ChargePayment(payment, amount, *session->GetClient());
        const std::string zoneName = session->GetPlace()->GetZone()->Name();
        m_revenueByZone[zoneName] += received;
        session->MarkPaid();
        std::cout << "  [оплата] сеанс №" << session->Id() << ": " << received
                  << " -> выручка зоны «" << zoneName << "»\n";
        return received;
    } catch (const ClubError& e) {
        // UC-3, расширение 4a: клиент отказался/не смог оплатить — долг
        std::cout << "  [долг] сеанс №" << session->Id() << " НЕ оплачен: " << e.what() << '\n';
        return Money::OfRubles(0);
    }
}

Money Club::ChargeDamage(Place* place, Client* client) {
    // Система сама РАСЧИТЫВАЕТ удержание: час простоя по тарифу места —
    // сломанное место не приносит выручки (UC-3, расширение 3a2)
    const Money damage = place->GetTariff()->Cost(60);
    if (client->Withdraw(damage)) {  // 3a3: удержание из баланса
        m_revenueByZone[place->GetZone()->Name()] += damage;
        std::cout << "  [повреждение] удержано " << damage << " из баланса "
                  << client->Name() << '\n';
    } else {
        m_uncollectedCharges[client->Name()] += damage;
        std::cout << "  [повреждение] на балансе " << client->Name() << " нет " << damage
                  << " — удержание отнесено к долгам\n";
    }
    return damage;
}

std::vector<const Session*> Club::UnpaidSessions() const {
    std::vector<const Session*> unpaid;
    for (const auto& session : m_sessions) {
        if (!session->IsActive() && !session->IsPaid()) {
            unpaid.push_back(session.get());
        }
    }
    return unpaid;
}

// --- поломки и ремонт --------------------------------------------------------------

RepairTicket& Club::RegisterBreakdown(Place* place, const std::string& reason) {
    if (place == nullptr) {
        throw ClubError{ "место не найдено" };
    }
    // UC-5, расширение 2a: если на месте шёл сеанс — досрочно закрывается
    // по фактическому времени (правило 7: сначала сеанс, потом поломка)
    if (Session* active = place->CurrentSession(); active != nullptr) {
        active->Finish(m_now);
        place->Release();
        std::cout << "  [поломка] сеанс №" << active->Id() << " закрыт ДОСРОЧНО ("
                  << active->DurationMinutes() << " мин, к оплате " << active->Cost()
                  << ") — клиенту предложат другое место\n";
    }
    RepairTicket& ticket = *place->MarkBroken(reason);
    std::cout << "  [поломка] место №" << place->Number() << ": " << reason
              << " -> " << ToString(ticket) << '\n';
    return ticket;
}

void Club::SendToRepair(Place* place) {
    RepairTicket* ticket = place->OpenTicket();
    if (ticket == nullptr) {
        throw ClubError{ "открытой заявки у места №" + std::to_string(place->Number()) + " нет" };
    }
    place->SendToRepair();
    std::cout << "  [ремонт] заявка передана технику: " << ToString(*ticket) << '\n';
}

void Club::FinishRepair(Place* place) {
    RepairTicket* ticket = place->OpenTicket();
    if (ticket == nullptr) {
        throw ClubError{ "открытой заявки у места №" + std::to_string(place->Number()) + " нет" };
    }
    ticket->Close();
    place->FinishRepair();
    std::cout << "  [ремонт] место №" << place->Number() << " снова исправно, заявка закрыта\n";
}

// --- брони ---------------------------------------------------------------------------

Booking& Club::Book(Client* client, Place* place, ClubTime start, ClubTime end) {
    if (client == nullptr || FindClient(client->Name()) == nullptr) {
        throw ClubError{ "клиента нет в картотеке" };
    }
    if (place == nullptr) {
        throw ClubError{ "место не найдено" };
    }
    if (!start.IsAfter(m_now)) {
        throw ClubError{ "бронь только на будущее время (правило 8): сейчас "
                         + ToString(m_now) };
    }
    // Правило 3: пересечение проверяем ДО создания брони — конфликтная
    // бронь вообще не рождается
    for (const auto& booking : m_bookings) {
        if (booking->GetPlace() == place && !booking->IsClosed()
            && start.Minutes() < booking->End().Minutes()
            && booking->Start().Minutes() < end.Minutes()) {
            throw AlreadyBookedError{ place->Number(),
                                      "интервал " + ToString(start) + "–" + ToString(end)
                                          + " пересекается с существующей бронью" };
        }
    }
    auto booking = std::make_unique<Booking>(m_nextBookingId++, client, place, start, end);
    Booking& ref = *booking;
    m_bookings.push_back(std::move(booking));
    std::cout << "  [бронь] №" << ref.Id() << ": " << client->Name() << ", место №"
              << place->Number() << ", " << ToString(start) << "–" << ToString(end) << '\n';
    return ref;
}

Session& Club::ConfirmArrival(int bookingId) {
    Booking* booking = FindBooking(bookingId);
    if (booking == nullptr) {
        throw NotBookedError{ bookingId };  // подтверждать нечего
    }
    booking->Confirm();
    const int plannedMinutes = std::max(1, booking->End().Minus(m_now));  // до конца брони
    Session& session = OpenSession(booking->GetClient(), booking->GetPlace(), plannedMinutes);
    booking->Close();  // шаг 6: по брони открыт сеанс — бронь закрыта
    RemoveFromWaitingList(booking->GetClient()->Name());  // клиент дождался
    return session;
}

Booking* Club::FindBooking(int id) const {
    for (const auto& booking : m_bookings) {
        if (booking->Id() == id) {
            return booking.get();
        }
    }
    return nullptr;
}

// --- лист ожидания ---------------------------------------------------------------------

void Club::AddToWaitingList(const std::string& guest) {
    m_waitingList.push_back(guest);  // в хвост: быстрая операция deque
    m_waitingListHook(guest);
}

bool Club::RemoveFromWaitingList(const std::string& guest) {
    const auto it = std::find(m_waitingList.begin(), m_waitingList.end(), guest);
    if (it == m_waitingList.end()) {
        return false;
    }
    m_waitingList.erase(it);
    return true;
}

const std::deque<std::string>& Club::WaitingList() const {
    return m_waitingList;
}

void Club::SetWaitingListHook(std::function<void(const std::string&)> hook) {
    m_waitingListHook = std::move(hook);
}

// --- выручка и отчёты --------------------------------------------------------------------

const std::map<std::string, Money>& Club::Revenue() const {
    return m_revenueByZone;
}

Money Club::TotalRevenue() const {
    Money total;
    for (const auto& [zone, amount] : m_revenueByZone) {
        total += amount;
    }
    return total;
}

const std::map<std::string, Money>& Club::UncollectedCharges() const {
    return m_uncollectedCharges;
}

void Club::PrintZones() const {
    std::cout << "  Фонд клуба «" << m_name << "», время " << ToString(m_now) << ":\n";
    for (const auto& zone : m_zones) {
        std::cout << "  " << ToString(*zone) << '\n';
        for (const Place* place : zone->Places()) {
            std::cout << "    " << place->Describe() << '\n';
        }
    }
}

void Club::PrintClients() const {
    std::cout << "  Картотека («Вести картотеку клиентов»):\n";
    for (const auto& client : m_clients) {
        std::cout << "    " << ToString(*client) << '\n';
    }
}

void Club::PrintSessions() const {
    std::cout << "  Сеансы:\n";
    for (const auto& session : m_sessions) {
        std::cout << "    " << ToString(*session) << '\n';
    }
}

void Club::PrintBookings() const {
    std::cout << "  Брони:\n";
    for (const auto& booking : m_bookings) {
        std::cout << "    " << ToString(*booking) << '\n';
    }
}

void Club::PrintTickets() const {
    std::cout << "  Заявки на ремонт:\n";
    for (const auto& zone : m_zones) {
        for (const Place* place : zone->Places()) {
            for (const auto& ticket : place->Tickets()) {
                std::cout << "    " << ToString(*ticket) << '\n';
            }
        }
    }
}

const std::string& Club::Title() const {
    return m_name;
}

}  // namespace cyberclub
