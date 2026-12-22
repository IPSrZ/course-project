import java.util.List;
import java.util.Scanner;

// Консольный администратор киберклуба — главный класс программы.
// Два режима запуска:
//   java Main          — интерактивное меню администратора (актёр «Администратор»);
//   java Main --demo   — автопрогон демонстрационного сценария (для отчёта):
//                        UC-1 «Открыть сеанс», UC-3 «Завершить сеанс» с
//                        расширением «Удержать стоимость повреждения»,
//                        UC-5 «Зарегистрировать поломку», бронирование (С-2),
//                        ремонт (актёр «Техник») и проверки всех восьми правил.
public final class Main {
    private static final Scanner IN = new Scanner(System.in);

    public static void main(String[] args) {
        Club club = new Club("Киберклуб «Ползунов Arena»");
        fillClub(club);
        if (args.length > 0 && args[0].equalsIgnoreCase("--demo")) {
            runDemo(club);
        } else {
            runMenu(club);
        }
    }

    // --- подготовка клуба: зоны, места, тарифы -------------------------------

    private static void fillClub(Club club) {
        Zone main = new Zone("Основная", 2);
        Zone vip = new Zone("VIP", 3);
        Zone consoles = new Zone("Приставки", 1);
        club.addZone(main);
        club.addZone(vip);
        club.addZone(consoles);

        Tariff perMinute50 = new PerMinuteTariff(new Money(0, 50)); // 50 коп за минуту
        Tariff perMinute60 = new PerMinuteTariff(new Money(0, 60));
        Tariff hourly300 = new HourlyTariff(Money.ofRubles(300));   // 300 руб за час

        // Место = компьютер с периферией (композиция, кратность 1..*)
        new Place(1, main, perMinute50, List.of(
                new Hardware("монитор AOC 24\""), new Hardware("клавиатура"),
                new Hardware("мышь"), new Hardware("наушники")));
        new Place(2, main, perMinute50, List.of(
                new Hardware("монитор AOC 24\""), new Hardware("клавиатура"),
                new Hardware("мышь"), new Hardware("наушники")));
        new Place(3, vip, hourly300, List.of(
                new Hardware("монитор LG 27\" 240 Гц"), new Hardware("клавиатура механическая"),
                new Hardware("мышь игровая"), new Hardware("наушники с микрофоном")));
        new Place(4, consoles, perMinute60, List.of(
                new Hardware("телевизор 55\""), new Hardware("геймпад")));
    }

    // --- интерактивный режим ---------------------------------------------------

    private static void runMenu(Club club) {
        System.out.println("Консольный администратор киберклуба. Команда 0 — выход.");
        boolean running = true;
        while (running) {
            printMenu(club);
            String line = IN.nextLine().trim();
            if (line.isEmpty()) {
                continue;
            }
            try {
                running = handleCommand(club, Integer.parseInt(line));
            } catch (NumberFormatException e) {
                System.out.println("  команда — целое число, попробуйте ещё раз");
            } catch (ClubException e) {
                // Все нарушения правил предметной области доходят сюда:
                // администратор видит ОТКАЗ с формулировкой правила
                System.out.println("  [правило] отказ: " + e.getMessage());
            }
        }
        System.out.println("Смена закрыта. Итоговая выручка: " + club.totalRevenue());
    }

    private static void printMenu(Club club) {
        System.out.println();
        System.out.println("==== Администратор | " + club.title() + " | время " + club.now() + " ====");
        System.out.println(" 1 — картотека: завести клиента (с депозитом)");
        System.out.println(" 2 — фонд: зоны и места");
        System.out.println(" 3 — открыть сеанс (UC-1)");
        System.out.println(" 4 — завершить сеанс / принять оплату (UC-3)");
        System.out.println(" 5 — забронировать место (С-2)");
        System.out.println(" 6 — подтвердить приход по брони (С-2, шаг 5)");
        System.out.println(" 7 — зарегистрировать поломку (UC-5)");
        System.out.println(" 8 — ремонт: передать в ремонт / выполнить (Техник)");
        System.out.println(" 9 — перевести часы вперёд");
        System.out.println("10 — полный отчёт");
        System.out.println(" 0 — выход");
    }

    private static boolean handleCommand(Club club, int command) {
        switch (command) {
            case 0 -> {
                return false;
            }
            case 1 -> addClient(club);
            case 2 -> club.printZones();
            case 3 -> openSessionInteractive(club);
            case 4 -> closeSessionInteractive(club);
            case 5 -> bookInteractive(club);
            case 6 -> confirmBookingInteractive(club);
            case 7 -> breakdownInteractive(club);
            case 8 -> repairInteractive(club);
            case 9 -> {
                int minutes = readInt("на сколько минут перевести часы: ");
                club.advanceMinutes(minutes); // правило 5: только вперёд и на > 0
                System.out.println("  время: " + club.now());
            }
            case 10 -> printReport(club);
            default -> System.out.println("  нет такой команды");
        }
        return true;
    }

    private static void addClient(Club club) {
        String name = readLine("имя клиента: ");
        Client client = club.registerClient(name);
        int deposit = readIntOr("депозит при входе, руб (0 — без депозита): ", 0);
        if (deposit > 0) {
            client.deposit(Money.ofRubles(deposit));
            System.out.println("  баланс " + client.name() + ": " + client.balance());
        }
    }

    private static void openSessionInteractive(Club club) {
        String name = readLine("клиент: ");
        Client client = club.findClient(name);
        if (client == null) {
            throw new ClubException("клиента «" + name + "» нет в картотеке — заведите командой 1 (UC-1, 1a)");
        }
        printFreePlaces(club);
        String zoneName = readLine("зона (Enter — любая): ");
        Place place;
        if (zoneName.isEmpty()) {
            place = null;
            for (Zone zone : club.zones()) {
                place = zone.findFreePlace(); // ПодобратьМесто по очереди зон
                if (place != null) {
                    break;
                }
            }
        } else {
            place = club.findPlaceInZone(zoneName);
        }
        if (place == null) {
            throw new ClubException("свободных исправных мест нет (UC-1, 2a) — предложите клиенту бронь");
        }
        int number = readIntOr("номер места (" + place.number() + " — подобрано автоматически): ", place.number());
        Place chosen = number == place.number() ? place : club.findPlace(number);
        int minutes = readInt("планируемая длительность, мин: ");
        club.openSession(client, chosen, minutes);
    }

    private static void printFreePlaces(Club club) {
        System.out.println("  свободные места:");
        boolean any = false;
        for (Zone zone : club.zones()) {
            for (Place place : zone.places()) {
                if (place.isFree()) {
                    System.out.println("    " + place.describe());
                    any = true;
                }
            }
        }
        if (!any) {
            System.out.println("    (нет — свободных исправных мест не осталось)");
        }
    }

    private static void closeSessionInteractive(Club club) {
        List<Session> active = club.activeSessions();
        if (active.isEmpty()) {
            throw new ClubException("активных сеансов нет");
        }
        System.out.println("  активные сеансы:");
        for (Session session : active) {
            System.out.println("    " + session);
        }
        Session session = club.findSession(readInt("номер сеанса: "));
        if (session == null) {
            throw new ClubException("сеанса с таким номером нет");
        }
        if (session.isActive()) {
            club.finishSession(session); // UC-3: время конца, расчёт, освобождение места
            if (askYes("обнаружено повреждение оборудования? (y/н): ")) {
                String reason = readLine("причина повреждения: ");
                club.registerBreakdown(session.place(), reason); // extend UC-3, 3a1
                club.chargeDamage(session.place(), session.client()); // 3a2–3a3
            }
        }
        takePaymentInteractive(club, session); // UC-3, шаг 4 (или доплата досрочного)
    }

    private static void takePaymentInteractive(Club club, Session session) {
        if (session.isPaid()) {
            System.out.println("  сеанс №" + session.id() + " уже оплачен");
            return;
        }
        int way = readInt("способ оплаты: 1 — наличные, 2 — карта, 3 — с депозита: ");
        Payment payment = switch (way) {
            case 1 -> new CashPayment(Money.ofRubles(readInt("сдано наличными, руб: ")));
            case 2 -> new CardPayment(readLine("маска карты: "));
            case 3 -> new DebtPayment();
            default -> throw new ClubException("неизвестный способ оплаты");
        };
        club.takePayment(session, payment); // долг зафиксируется автоматически
    }

    private static void bookInteractive(Club club) {
        String name = readLine("клиент: ");
        Client client = club.findClient(name);
        if (client == null) {
            throw new ClubException("клиента «" + name + "» нет в картотеке");
        }
        club.printZones();
        int number = readInt("номер места: ");
        ClubTime start = ClubTime.parse(readLine("начало «ЧЧ:ММ»: "));
        ClubTime end = ClubTime.parse(readLine("конец «ЧЧ:ММ»: "));
        club.book(client, club.findPlace(number), start, end);
    }

    private static void confirmBookingInteractive(Club club) {
        club.printBookings();
        club.confirmArrival(readInt("номер брони: "));
    }

    private static void breakdownInteractive(Club club) {
        int number = readInt("номер места: ");
        Place place = club.findPlace(number);
        if (place == null) {
            throw new ClubException("места №" + number + " нет в фонде");
        }
        String reason = readLine("причина поломки: ");
        club.registerBreakdown(place, reason);
        // Досрочный сеанс оплачивается отдельно командой 4 (UC-5, 2a1)
    }

    private static void repairInteractive(Club club) {
        club.printTickets();
        int step = readInt("1 — передать место в ремонт, 2 — выполнить ремонт: ");
        Place place = club.findPlace(readInt("номер места: "));
        if (place == null) {
            throw new ClubException("места с таким номером нет");
        }
        if (step == 1) {
            club.sendToRepair(place);
        } else {
            club.finishRepair(place);
        }
    }

    private static void printReport(Club club) {
        System.out.println();
        System.out.println("  -------- ОТЧЁТ --------");
        club.printZones();
        club.printClients();
        club.printSessions();
        club.printBookings();
        club.printTickets();
        System.out.println("  Выручка по зонам (TreeMap): " + club.revenue());
        System.out.println("  Итого выручка: " + club.totalRevenue());
        System.out.println("  Неоплаченные сеансы (долг): " + club.unpaidSessions());
        System.out.println("  Несобранные удержания: " + club.uncollectedCharges());
        System.out.println("  Лист ожидания: " + club.waitingList());
    }

    // --- демо-режим: весь день клуба одним прогоном ------------------------------

    private static void runDemo(Club club) {
        System.out.println("Демо-сценарий клуба «" + club.title() + "». Время старта: " + club.now());

        section("Подготовка: зоны, места, тарифы, картотека");
        club.printZones();
        Client ivanov = club.registerClient("Иванов");
        Client petrov = club.registerClient("Петров");
        Client sidorov = club.registerClient("Сидоров");
        club.registerClient("Гаврилов");
        club.registerClient("Демидов");
        club.registerClient("Ерёмин");
        ivanov.deposit(Money.ofRubles(1000)); // депозит вносится при входе
        petrov.deposit(Money.ofRubles(20));
        System.out.println("  Иванов внёс депозит 1000 руб, Петров — 20 руб");

        section("UC-1 «Открыть сеанс»: Иванов -> VIP, план 90 мин");
        Place vipPlace = club.findPlaceInZone("VIP"); // ПодобратьМесто -> НайтиСвободноеМесто
        Session s1 = club.openSession(ivanov, vipPlace, 90);
        // почасовой тариф: 90 мин -> 2 часа (округление вверх) = 600 руб

        section("Проверка правил при открытии сеанса");
        expectReject("то же место Петрову — место уже занято (правило 1)",
                () -> club.openSession(petrov, vipPlace, 60));
        expectReject("второй сеанс Иванову — активный может быть только один (правило 2)",
                () -> club.openSession(ivanov, club.findPlaceInZone("Основная"), 30));
        expectReject("длительность -5 мин (правило 5)",
                () -> club.openSession(ivanov, club.findPlaceInZone("Приставки"), -5));

        section("UC-3 «Завершить сеанс»: часы +80 мин (11:20), оплата картой");
        club.advanceMinutes(80);
        club.finishSession(s1); // факт 80 мин -> 2 часа -> 600 руб
        club.takePayment(s1, new CardPayment("4276 **** **** 0042"));

        section("UC-1: Петров -> Основная №2, план 60 мин; часы +30 мин (11:50)");
        Place mainPlace2 = club.findPlace(2);
        Session s2 = club.openSession(petrov, mainPlace2, 60);
        club.advanceMinutes(30);

        section("UC-3 + extend «Удержать стоимость повреждения»: пролит кофе на клавиатуру");
        club.finishSession(s2);                                          // 30 мин поминутно = 15 руб
        RepairTicket t2 = club.registerBreakdown(mainPlace2, "пролит кофе на клавиатуру"); // 3a1
        club.chargeDamage(mainPlace2, petrov);                           // 3a2–3a3: час простоя 30 руб, на балансе 20 -> долг
        club.takePayment(s2, new CashPayment(Money.ofRubles(15)));       // возврат к шагу 4: сам сеанс

        section("UC-1: Сидоров -> Основная №1, план 120 мин; часы +40 мин (12:30)");
        Place mainPlace1 = club.findPlace(1);
        Session s3 = club.openSession(sidorov, mainPlace1, 120);
        club.advanceMinutes(40);

        section("UC-5 «Зарегистрировать поломку» во время сеанса (расширение 2a)");
        RepairTicket t1 = club.registerBreakdown(mainPlace1, "сгорел блок питания монитора");
        club.takePayment(s3, new CashPayment(Money.ofRubles(20))); // досрочный сеанс: факт 40 мин = 20 руб
        expectReject("повторная регистрация поломки того же места (UC-5, *a)",
                () -> club.registerBreakdown(mainPlace1, "всё ещё не работает"));

        section("С-4 шаг 4: клиенту немедленно предлагают свободное место");
        Session s4 = club.openSession(sidorov, vipPlace, 60); // пересадка в VIP
        expectReject("сломать место с активным сеансом напрямую (правило 7: сначала сеанс)",
                () -> vipPlace.markBroken("прямая попытка в обход клуба"));
        System.out.println("  правило 7 соблюдается и на уровне клуба: registerBreakdown");
        System.out.println("  сначала досрочно закрывает сеанс, потом выводит место из строя");

        section("UC-1, расширение 2a: свободных исправных мест нет -> лист ожидания");
        Client demidov = club.findClient("Демидов");
        Session s5 = club.openSession(demidov, club.findPlaceInZone("Приставки"), 30);
        Client gavrilov = club.findClient("Гаврилов");
        expectReject("сеанс на сломанном месте (правило 4)",
                () -> club.openSession(gavrilov, mainPlace2, 10));
        if (club.findPlaceInZone("Основная") == null) {
            System.out.println("  [клуб] в «Основной» зоне свободных исправных мест нет — возможна бронь на вечер");
            club.addToWaitingList("Гаврилов");
            club.addToWaitingList("Ерёмин");
        }

        section("UC «Забронировать место» (С-2): Гаврилов -> №1 на 19:00–20:00");
        Booking b1 = club.book(gavrilov, mainPlace1, ClubTime.of(19, 0), ClubTime.of(20, 0));
        expectReject("пересекающаяся бронь на то же место (правило 3)",
                () -> club.book(gavrilov, mainPlace1, ClubTime.of(19, 30), ClubTime.of(20, 30)));
        expectReject("бронь на время в прошлом (правило 8)",
                () -> club.book(gavrilov, mainPlace1, ClubTime.of(11, 0), ClubTime.of(12, 0)));

        section("Ремонт (актёр Техник), журнал с AutoCloseable (ЛР3)");
        club.sendToRepair(mainPlace1);
        club.sendToRepair(mainPlace2);
        try (IssueLog log = new IssueLog("ремонтный журнал смены")) {
            log.write(t1 + ": заменить блок питания");
            log.write(t2 + ": заменить клавиатуру");
            log.write("техник: обе заявки выполнены");
        }
        club.finishRepair(mainPlace1);
        club.finishRepair(mainPlace2);

        section("С-2, шаги 5–6: часы +400 мин (19:10), приход по брони");
        club.advanceMinutes(400);
        club.confirmArrival(b1.id()); // сеанс Гаврилову на №1 до 20:00 (план 50 мин)

        section("Отчёт по клубу на конец смены");
        club.printZones();
        club.printClients();
        club.printSessions();
        club.printBookings();
        club.printTickets();
        System.out.println("  Выручка по зонам (TreeMap, ключи отсортированы): " + club.revenue());
        System.out.println("  Итого выручка: " + club.totalRevenue());
        System.out.println("  Неоплаченные сеансы (долг): " + club.unpaidSessions());
        System.out.println("  Несобранные удержания (долги): " + club.uncollectedCharges());
        System.out.println("  Лист ожидания: " + club.waitingList());
        System.out.println();
        System.out.println("Демо завершено: показаны все шесть вариантов использования и все восемь правил.");
    }

    // --- вспомогательные ------------------------------------------------------

    private static void section(String title) {
        System.out.println();
        System.out.println("=== " + title + " ===");
    }

    // Попытка нарушить правило: клуб обязан отказать — это и есть проверка правил
    private static void expectReject(String attempt, Runnable action) {
        System.out.println("  [попытка] " + attempt);
        try {
            action.run();
            System.out.println("  [ОШИБКА ДЕМО] действие прошло — правило не сработало");
        } catch (ClubException e) {
            System.out.println("  [правило] отказ: " + e.getMessage());
        }
    }

    private static String readLine(String prompt) {
        System.out.print(prompt);
        return IN.nextLine().trim();
    }

    private static int readInt(String prompt) {
        while (true) {
            System.out.print(prompt);
            String line = IN.nextLine().trim();
            try {
                return Integer.parseInt(line);
            } catch (NumberFormatException e) {
                System.out.println("  нужно целое число");
            }
        }
    }

    // Ввод числа со значением по умолчанию: пустая строка — взять default
    private static int readIntOr(String prompt, int fallback) {
        System.out.print(prompt);
        String line = IN.nextLine().trim();
        if (line.isEmpty()) {
            return fallback;
        }
        try {
            return Integer.parseInt(line);
        } catch (NumberFormatException e) {
            return fallback;
        }
    }

    private static boolean askYes(String prompt) {
        String line = readLine(prompt);
        return line.equalsIgnoreCase("y") || line.equalsIgnoreCase("yes")
                || line.equalsIgnoreCase("д") || line.equalsIgnoreCase("да");
    }
}
