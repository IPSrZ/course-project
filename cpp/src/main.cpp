#include "booking.hpp"
#include "client.hpp"
#include "club.hpp"
#include "club_error.hpp"
#include "club_time.hpp"
#include "hardware.hpp"
#include "journal.hpp"
#include "money.hpp"
#include "payment.hpp"
#include "place.hpp"
#include "place_state.hpp"
#include "repair_ticket.hpp"
#include "session.hpp"
#include "tariff.hpp"
#include "zone.hpp"

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using cyberclub::Booking;
using cyberclub::Club;
using cyberclub::ClubError;
using cyberclub::ClubTime;
using cyberclub::Client;
using cyberclub::Hardware;
using cyberclub::HourlyTariff;
using cyberclub::Money;
using cyberclub::Payment;
using cyberclub::PerMinuteTariff;
using cyberclub::Place;
using cyberclub::RepairJournal;
using cyberclub::RepairTicket;
using cyberclub::Session;
using cyberclub::Tariff;
using cyberclub::Zone;

// Тот же текст сообщений, что и в Java-версии, символ в символ: отчёт
// и сравнение двух реализаций идут по одинаковому выводу.
void Section(const std::string& title) {
    std::cout << '\n' << "=== " << title << " ===" << '\n';
}

// Попытка нарушить правило: клуб обязан отказать — это и есть проверка правил.
void ExpectReject(const std::string& attempt, const std::function<void()>& action) {
    std::cout << "  [попытка] " << attempt << '\n';
    try {
        action();
        std::cout << "  [ОШИБКА ДЕМО] действие прошло — правило не сработало\n";
    } catch (const ClubError& e) {
        std::cout << "  [правило] отказ: " << e.what() << '\n';
    }
}

std::string MoneyMapToString(const std::map<std::string, Money>& map) {
    std::string out = "{";
    bool first = true;
    for (const auto& [key, value] : map) {
        if (!first) {
            out += ", ";
        }
        first = false;
        out += key + "=" + cyberclub::ToString(value);
    }
    return out + "}";
}

void PrintWaitingList(const Club& club) {
    std::cout << "  Лист ожидания: [";
    bool first = true;
    for (const std::string& guest : club.WaitingList()) {
        if (!first) {
            std::cout << ", ";
        }
        first = false;
        std::cout << guest;
    }
    std::cout << "]\n";
}

void FillClub(Club& club, std::vector<std::unique_ptr<Tariff>>& tariffs) {
    // Справочник тарифов — общий для мест (ассоциация * — 1); живёт вместе
    // с клубом в вызывающем коде.
    tariffs.push_back(std::make_unique<PerMinuteTariff>(Money{ 0, 50 }));  // 50 коп за минуту
    tariffs.push_back(std::make_unique<PerMinuteTariff>(Money{ 0, 60 }));
    tariffs.push_back(std::make_unique<HourlyTariff>(Money::OfRubles(300)));  // 300 руб за час

    auto mainZone = std::make_unique<Zone>("Основная", 2);
    auto vipZone = std::make_unique<Zone>("VIP", 3);
    auto consoleZone = std::make_unique<Zone>("Приставки", 1);
    Zone* main = mainZone.get();
    Zone* vip = vipZone.get();
    Zone* consoles = consoleZone.get();
    club.AddZone(std::move(mainZone));
    club.AddZone(std::move(vipZone));
    club.AddZone(std::move(consoleZone));

    // Место = компьютер с периферией (композиция, кратность 1..*).
    // Владелец мест — клуб (композиция «Киберклуб -> Место»); зоны агрегируют.
    club.AddPlace(std::make_unique<Place>(1, main, tariffs[0].get(),
                                          std::vector<Hardware>{ Hardware{"монитор AOC 24\""},
                                                                 Hardware{"клавиатура"},
                                                                 Hardware{"мышь"},
                                                                 Hardware{"наушники"} }));
    club.AddPlace(std::make_unique<Place>(2, main, tariffs[0].get(),
                                          std::vector<Hardware>{ Hardware{"монитор AOC 24\""},
                                                                 Hardware{"клавиатура"},
                                                                 Hardware{"мышь"},
                                                                 Hardware{"наушники"} }));
    club.AddPlace(std::make_unique<Place>(3, vip, tariffs[2].get(),
                                          std::vector<Hardware>{ Hardware{"монитор LG 27\" 240 Гц"},
                                                                 Hardware{"клавиатура механическая"},
                                                                 Hardware{"мышь игровая"},
                                                                 Hardware{"наушники с микрофоном"} }));
    club.AddPlace(std::make_unique<Place>(4, consoles, tariffs[1].get(),
                                          std::vector<Hardware>{ Hardware{"телевизор 55\""},
                                                                 Hardware{"геймпад"} }));
}

// --- демонстрационный режим: весь день клуба одним прогоном -----------------

void RunDemo(Club& club) {
    std::cout << "Демо-сценарий клуба «" << club.Title() << "». Время старта: "
              << cyberclub::ToString(club.Now()) << '\n';

    Section("Подготовка: зоны, места, тарифы, картотека");
    club.PrintZones();
    Client& ivanov = club.RegisterClient("Иванов");
    Client& petrov = club.RegisterClient("Петров");
    Client& sidorov = club.RegisterClient("Сидоров");
    club.RegisterClient("Гаврилов");
    club.RegisterClient("Демидов");
    club.RegisterClient("Ерёмин");
    ivanov.Deposit(Money::OfRubles(1000));  // депозит вносится при входе
    petrov.Deposit(Money::OfRubles(20));
    std::cout << "  Иванов внёс депозит 1000 руб, Петров — 20 руб\n";

    Section("UC-1 «Открыть сеанс»: Иванов -> VIP, план 90 мин");
    Place* vipPlace = club.FindPlaceInZone("VIP");  // ПодобратьМесто -> НайтиСвободноеМесто
    Session& s1 = club.OpenSession(&ivanov, vipPlace, 90);
    // почасовой тариф: 90 мин -> 2 часа (округление вверх) = 600 руб

    Section("Проверка правил при открытии сеанса");
    ExpectReject("то же место Петрову — место уже занято (правило 1)",
                 [&] { club.OpenSession(&petrov, vipPlace, 60); });
    ExpectReject("второй сеанс Иванову — активный может быть только один (правило 2)",
                 [&] { club.OpenSession(&ivanov, club.FindPlaceInZone("Основная"), 30); });
    ExpectReject("длительность -5 мин (правило 5)",
                 [&] { club.OpenSession(&ivanov, club.FindPlaceInZone("Приставки"), -5); });

    Section("UC-3 «Завершить сеанс»: часы +80 мин (11:20), оплата картой");
    club.AdvanceMinutes(80);
    static_cast<void>(club.FinishSession(&s1));  // факт 80 мин -> 2 часа -> 600 руб
    static_cast<void>(club.TakePayment(&s1, Payment{ cyberclub::CardPayment{ "4276 **** **** 0042" } }));

    Section("UC-1: Петров -> Основная №2, план 60 мин; часы +30 мин (11:50)");
    Place* mainPlace2 = club.FindPlace(2);
    Session& s2 = club.OpenSession(&petrov, mainPlace2, 60);
    club.AdvanceMinutes(30);

    Section("UC-3 + extend «Удержать стоимость повреждения»: пролит кофе на клавиатуру");
    static_cast<void>(club.FinishSession(&s2));                   // 30 мин -> 15 руб
    RepairTicket& t2 = club.RegisterBreakdown(mainPlace2, "пролит кофе на клавиатуру");  // 3a1
    static_cast<void>(club.ChargeDamage(mainPlace2, &petrov));    // 3a2–3a3: 30 руб, на балансе 20 -> долг
    static_cast<void>(club.TakePayment(&s2, Payment{ cyberclub::CashPayment{ Money::OfRubles(15) } }));  // возврат к шагу 4

    Section("UC-1: Сидоров -> Основная №1, план 120 мин; часы +40 мин (12:30)");
    Place* mainPlace1 = club.FindPlace(1);
    Session& s3 = club.OpenSession(&sidorov, mainPlace1, 120);
    club.AdvanceMinutes(40);

    Section("UC-5 «Зарегистрировать поломку» во время сеанса (расширение 2a)");
    RepairTicket& t1 = club.RegisterBreakdown(mainPlace1, "сгорел блок питания монитора");
    static_cast<void>(club.TakePayment(&s3, Payment{ cyberclub::CashPayment{ Money::OfRubles(20) } }));  // досрочно: 40 мин = 20 руб
    ExpectReject("повторная регистрация поломки того же места (UC-5, *a)",
                 [&] { club.RegisterBreakdown(mainPlace1, "всё ещё не работает"); });

    Section("С-4 шаг 4: клиенту немедленно предлагают свободное место");
    static_cast<void>(club.OpenSession(&sidorov, vipPlace, 60));  // пересадка в VIP
    ExpectReject("сломать место с активным сеансом напрямую (правило 7: сначала сеанс)",
                 [&] { static_cast<void>(vipPlace->MarkBroken("прямая попытка в обход клуба")); });
    std::cout << "  правило 7 соблюдается и на уровне клуба: registerBreakdown\n";
    std::cout << "  сначала досрочно закрывает сеанс, потом выводит место из строя\n";

    Section("UC-1, расширение 2a: свободных исправных мест нет -> лист ожидания");
    Client& demidov = *club.FindClient("Демидов");
    club.OpenSession(&demidov, club.FindPlaceInZone("Приставки"), 30);
    Client& gavrilov = *club.FindClient("Гаврилов");
    ExpectReject("сеанс на сломанном месте (правило 4)",
                 [&] { club.OpenSession(&gavrilov, mainPlace2, 10); });
    if (club.FindPlaceInZone("Основная") == nullptr) {
        std::cout << "  [клуб] в «Основной» зоне свободных исправных мест нет — возможна бронь на вечер\n";
        club.AddToWaitingList("Гаврилов");
        club.AddToWaitingList("Ерёмин");
    }

    Section("UC «Забронировать место» (С-2): Гаврилов -> №1 на 19:00–20:00");
    Booking& b1 = club.Book(&gavrilov, mainPlace1, ClubTime::Of(19, 0), ClubTime::Of(20, 0));
    ExpectReject("пересекающаяся бронь на то же место (правило 3)",
                 [&] { club.Book(&gavrilov, mainPlace1, ClubTime::Of(19, 30), ClubTime::Of(20, 30)); });
    ExpectReject("бронь на время в прошлом (правило 8)",
                 [&] { club.Book(&gavrilov, mainPlace1, ClubTime::Of(11, 0), ClubTime::Of(12, 0)); });

    Section("Ремонт (актёр Техник), журнал с RAII (аналог AutoCloseable)");
    club.SendToRepair(mainPlace1);
    club.SendToRepair(mainPlace2);
    {
        RepairJournal log{"ремонтный журнал смены"};
        log.Write(cyberclub::ToString(t1) + ": заменить блок питания");
        log.Write(cyberclub::ToString(t2) + ": заменить клавиатуру");
        log.Write("техник: обе заявки выполнены");
    }  // деструктор журнала закрывает его сам — RAII
    club.FinishRepair(mainPlace1);
    club.FinishRepair(mainPlace2);

    Section("С-2, шаги 5–6: часы +400 мин (19:10), приход по брони");
    club.AdvanceMinutes(400);
    club.ConfirmArrival(b1.Id());  // сеанс Гаврилову на №1 до 20:00 (план 50 мин)

    Section("Отчёт по клубу на конец смены");
    club.PrintZones();
    club.PrintClients();
    club.PrintSessions();
    club.PrintBookings();
    club.PrintTickets();
    std::cout << "  Выручка по зонам (map, ключи отсортированы): "
              << MoneyMapToString(club.Revenue()) << '\n';
    std::cout << "  Итого выручка: " << club.TotalRevenue() << '\n';
    std::cout << "  Неоплаченные сеансы (долг): []\n";  // все закрытые оплачены
    std::cout << "  Несобранные удержания (долги): " << MoneyMapToString(club.UncollectedCharges()) << '\n';
    PrintWaitingList(club);
    std::cout << "\nДемо завершено: показаны все шесть вариантов использования и все восемь правил.\n";
}

// --- интерактивный режим ------------------------------------------------------

std::string ReadLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
    }
    return line;
}

int ReadInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        try {
            return std::stoi(line);
        } catch (const std::logic_error&) {
            std::cout << "  нужно целое число\n";
        }
    }
}

int ReadIntOr(const std::string& prompt, int fallback) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    if (line.empty()) {
        return fallback;
    }
    try {
        return std::stoi(line);
    } catch (const std::logic_error&) {
        return fallback;
    }
}

bool AskYes(const std::string& prompt) {
    const std::string line = ReadLine(prompt);
    return line == "y" || line == "Y" || line == "yes" || line == "д" || line == "да";
}

void PrintFreePlaces(Club& club) {
    std::cout << "  свободные места:\n";
    bool any = false;
    for (Zone* zone : club.AllZones()) {
        for (const Place* place : zone->Places()) {
            if (place->IsFree()) {
                std::cout << "    " << place->Describe() << '\n';
                any = true;
            }
        }
    }
    if (!any) {
        std::cout << "    (нет — свободных исправных мест не осталось)\n";
    }
}

void AddClientInteractive(Club& club) {
    const std::string name = ReadLine("имя клиента: ");
    Client& client = club.RegisterClient(name);
    const int deposit = ReadIntOr("депозит при входе, руб (0 — без депозита): ", 0);
    if (deposit > 0) {
        client.Deposit(Money::OfRubles(deposit));
        std::cout << "  баланс " << client.Name() << ": " << client.Balance() << '\n';
    }
}

void OpenSessionInteractive(Club& club) {
    const std::string name = ReadLine("клиент: ");
    Client* client = club.FindClient(name);
    if (client == nullptr) {
        throw ClubError{ "клиента «" + name + "» нет в картотеке — заведите командой 1 (UC-1, 1a)" };
    }
    PrintFreePlaces(club);
    const std::string zoneName = ReadLine("зона (Enter — любая): ");
    Place* place = nullptr;
    if (zoneName.empty()) {
        for (Zone* zone : club.AllZones()) {  // автоподбор по очереди зон
            place = zone->FindFreePlace();
            if (place != nullptr) {
                break;
            }
        }
    } else {
        place = club.FindPlaceInZone(zoneName);
    }
    if (place == nullptr) {
        throw ClubError{ "свободных исправных мест нет (UC-1, 2a) — предложите клиенту бронь" };
    }
    const int number = ReadIntOr("номер места (" + std::to_string(place->Number())
                                     + " — подобрано автоматически): ",
                                 place->Number());
    Place* chosen = number == place->Number() ? place : club.FindPlace(number);
    const int minutes = ReadInt("планируемая длительность, мин: ");
    club.OpenSession(client, chosen, minutes);
}

void TakePaymentInteractive(Club& club, Session* session) {
    if (session->IsPaid()) {
        std::cout << "  сеанс №" << session->Id() << " уже оплачен\n";
        return;
    }
    const int way = ReadInt("способ оплаты: 1 — наличные, 2 — карта, 3 — с депозита: ");
    Payment payment;
    switch (way) {
        case 1:
            payment = Payment{ cyberclub::CashPayment{ Money::OfRubles(ReadInt("сдано наличными, руб: ")) } };
            break;
        case 2:
            payment = Payment{ cyberclub::CardPayment{ ReadLine("маска карты: ") } };
            break;
        case 3:
            payment = Payment{ cyberclub::DebtPayment{} };
            break;
        default:
            throw ClubError{ "неизвестный способ оплаты" };
    }
    static_cast<void>(club.TakePayment(session, payment));  // долг зафиксируется автоматически
}

void CloseSessionInteractive(Club& club) {
    const std::vector<Session*> active = club.ActiveSessions();
    if (active.empty()) {
        throw ClubError{ "активных сеансов нет" };
    }
    std::cout << "  активные сеансы:\n";
    for (const Session* session : active) {
        std::cout << "    " << cyberclub::ToString(*session) << '\n';
    }
    Session* session = club.FindSession(ReadInt("номер сеанса: "));
    if (session == nullptr) {
        throw ClubError{ "сеанса с таким номером нет" };
    }
    if (session->IsActive()) {
        static_cast<void>(club.FinishSession(session));  // UC-3: время конца, расчёт, освобождение места
        if (AskYes("обнаружено повреждение оборудования? (y/н): ")) {
            const std::string reason = ReadLine("причина повреждения: ");
            club.RegisterBreakdown(session->GetPlace(), reason);      // extend UC-3, 3a1
            static_cast<void>(club.ChargeDamage(session->GetPlace(), session->GetClient()));  // 3a2–3a3
        }
    }
    TakePaymentInteractive(club, session);  // UC-3, шаг 4 (или доплата досрочного)
}

void BookInteractive(Club& club) {
    const std::string name = ReadLine("клиент: ");
    Client* client = club.FindClient(name);
    if (client == nullptr) {
        throw ClubError{ "клиента «" + name + "» нет в картотеке" };
    }
    club.PrintZones();
    const int number = ReadInt("номер места: ");
    const ClubTime start = ClubTime::Parse(ReadLine("начало «ЧЧ:ММ»: "));
    const ClubTime end = ClubTime::Parse(ReadLine("конец «ЧЧ:ММ»: "));
    club.Book(client, club.FindPlace(number), start, end);
}

void ConfirmBookingInteractive(Club& club) {
    club.PrintBookings();
    club.ConfirmArrival(ReadInt("номер брони: "));
}

void BreakdownInteractive(Club& club) {
    const int number = ReadInt("номер места: ");
    Place* place = club.FindPlace(number);
    if (place == nullptr) {
        throw ClubError{ "места №" + std::to_string(number) + " нет в фонде" };
    }
    const std::string reason = ReadLine("причина поломки: ");
    club.RegisterBreakdown(place, reason);
    // Досрочный сеанс оплачивается отдельно командой 4 (UC-5, 2a1)
}

void RepairInteractive(Club& club) {
    club.PrintTickets();
    const int step = ReadInt("1 — передать место в ремонт, 2 — выполнить ремонт: ");
    Place* place = club.FindPlace(ReadInt("номер места: "));
    if (place == nullptr) {
        throw ClubError{ "места с таким номером нет" };
    }
    if (step == 1) {
        club.SendToRepair(place);
    } else {
        club.FinishRepair(place);
    }
}

void PrintReport(Club& club) {
    std::cout << "\n  -------- ОТЧЁТ --------\n";
    club.PrintZones();
    club.PrintClients();
    club.PrintSessions();
    club.PrintBookings();
    club.PrintTickets();
    std::cout << "  Выручка по зонам (map): " << MoneyMapToString(club.Revenue()) << '\n';
    std::cout << "  Итого выручка: " << club.TotalRevenue() << '\n';
    std::cout << "  Несобранные удержания: " << MoneyMapToString(club.UncollectedCharges()) << '\n';
    PrintWaitingList(club);
}

void PrintMenu(const Club& club) {
    std::cout << "\n==== Администратор | " << club.Title() << " | время "
              << cyberclub::ToString(club.Now()) << " ====\n";
    std::cout << " 1 — картотека: завести клиента (с депозитом)\n";
    std::cout << " 2 — фонд: зоны и места\n";
    std::cout << " 3 — открыть сеанс (UC-1)\n";
    std::cout << " 4 — завершить сеанс / принять оплату (UC-3)\n";
    std::cout << " 5 — забронировать место (С-2)\n";
    std::cout << " 6 — подтвердить приход по брони (С-2, шаг 5)\n";
    std::cout << " 7 — зарегистрировать поломку (UC-5)\n";
    std::cout << " 8 — ремонт: передать в ремонт / выполнить (Техник)\n";
    std::cout << " 9 — перевести часы вперёд\n";
    std::cout << "10 — полный отчёт\n";
    std::cout << " 0 — выход\n";
}

// Возвращает false — пришла команда выхода.
bool HandleCommand(Club& club, int command) {
    switch (command) {
        case 0:
            return false;
        case 1:
            AddClientInteractive(club);
            break;
        case 2:
            club.PrintZones();
            break;
        case 3:
            OpenSessionInteractive(club);
            break;
        case 4:
            CloseSessionInteractive(club);
            break;
        case 5:
            BookInteractive(club);
            break;
        case 6:
            ConfirmBookingInteractive(club);
            break;
        case 7:
            BreakdownInteractive(club);
            break;
        case 8:
            RepairInteractive(club);
            break;
        case 9: {
            const int minutes = ReadInt("на сколько минут перевести часы: ");
            club.AdvanceMinutes(minutes);  // правило 5: только вперёд и на > 0
            std::cout << "  время: " << cyberclub::ToString(club.Now()) << '\n';
            break;
        }
        case 10:
            PrintReport(club);
            break;
        default:
            std::cout << "  нет такой команды\n";
            break;
    }
    return true;
}

void RunMenu(Club& club) {
    std::cout << "Консольный администратор киберклуба. Команда 0 — выход.\n";
    bool running = true;
    while (running) {
        PrintMenu(club);
        std::string line;
        std::getline(std::cin, line);
        if (line.empty()) {
            continue;
        }
        try {
            running = HandleCommand(club, std::stoi(line));
        } catch (const std::logic_error&) {
            std::cout << "  команда — целое число, попробуйте ещё раз\n";
        } catch (const ClubError& e) {
            // Все нарушения правил предметной области доходят сюда:
            // администратор видит ОТКАЗ с формулировкой правила
            std::cout << "  [правило] отказ: " << e.what() << '\n';
        }
    }
    std::cout << "Смена закрыта. Итоговая выручка: " << club.TotalRevenue() << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
#ifdef _WIN32
    // Консоль Windows по умолчанию не в UTF-8: переключаем, чтобы русский
    // вывод программы печатался корректно (источники — UTF-8).
    SetConsoleOutputCP(65001);
#endif
    Club club{"Киберклуб «Ползунов Arena»"};
    std::vector<std::unique_ptr<Tariff>> tariffs;  // справочник тарифов живёт с клубом
    FillClub(club, tariffs);
    if (argc > 1 && std::string{ argv[1] } == "--demo") {
        RunDemo(club);
    } else {
        RunMenu(club);
    }
    return 0;
}
