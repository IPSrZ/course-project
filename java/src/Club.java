import java.util.ArrayList;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Consumer;

// Киберклуб — владелец фонда и зон (композиции 1 — 1..*), открывает и
// закрывает сеансы по правилам. Операции с диаграммы классов задания 3:
// НайтиКлиента, ПодобратьМесто, ОткрытьСеанс, ВнестиОплату,
// ЗарегистрироватьПоломку. Коллекции подобраны под сценарий доступа (ЛР7):
//   ArrayList  — зоны/клиенты/сеансы/брони: частый перебор и доступ по индексу,
//   LinkedList — лист ожидания: быстрые вставка/удаление с концов,
//   TreeMap    — выручка по зонам и долги: ключи всегда отсортированы.
public final class Club {
    private final String name; // название {readOnly}

    private final ArrayList<Zone> zones = new ArrayList<>();          // композиция 1 — 1..*
    private final ArrayList<Client> clients = new ArrayList<>();      // картотека
    private final ArrayList<Session> sessions = new ArrayList<>();
    private final ArrayList<Booking> bookings = new ArrayList<>();
    private final LinkedList<String> waitingList = new LinkedList<>();
    private final TreeMap<String, Money> revenueByZone = new TreeMap<>();
    private final TreeMap<String, Money> uncollectedCharges = new TreeMap<>(); // несобранные удержания

    // «Часы клуба»: в консольной модели время движется, когда администратор
    // его переводит (команда «перевести часы»). В реальной системе вместо
    // этого были бы системные часы.
    private ClubTime now = ClubTime.of(10, 0);
    private int nextSessionId = 1;
    private int nextBookingId = 1;

    // Поведение объекта в поле (аналог std::function из ЛР7): реакцию на
    // добавление в лист ожидания можно подменить без изменения класса
    private Consumer<String> waitingListHook =
            guest -> System.out.println("  [уведомление] " + guest + " добавлен в лист ожидания");

    public Club(String name) {
        this.name = name;
    }

    // --- время --------------------------------------------------------------

    public ClubTime now() {
        return now;
    }

    public void advanceMinutes(int minutes) {
        if (minutes <= 0) {
            throw new InvalidDurationException(minutes);
        }
        now = now.plus(minutes);
    }

    // --- структура клуба ------------------------------------------------------

    public void addZone(Zone zone) {
        zones.add(zone);
    }

    public Zone findZone(String zoneName) {
        return zones.stream().filter(z -> z.name().equals(zoneName)).findFirst().orElse(null);
    }

    public List<Zone> zones() {
        return List.copyOf(zones);
    }

    // Поиск места по номеру во всех зонах сразу
    public Place findPlace(int number) {
        return zones.stream()
                .flatMap(z -> z.places().stream())
                .filter(p -> p.number() == number)
                .findFirst()
                .orElse(null);
    }

    // --- картотека (UC «Вести картотеку клиентов»: CRUD свёрнут в одну цель) --

    // Повторный завод не создаёт дубль: картотека хранит клиента один раз
    public Client registerClient(String name) {
        Client existing = findClient(name);
        if (existing != null) {
            return existing;
        }
        Client client = new Client(name);
        clients.add(client);
        System.out.println("  [картотека] заведён клиент: " + client);
        return client;
    }

    // НайтиКлиента(имя) : Клиент [0..1] {query}
    public Client findClient(String name) {
        return clients.stream().filter(c -> c.name().equals(name)).findFirst().orElse(null);
    }

    public List<Client> clients() {
        return List.copyOf(clients);
    }

    // ПодобратьМесто(зона) : Место [0..1] {query} — клуб делегирует зоне
    // (внутри вызывается Зона.НайтиСвободноеМесто())
    public Place findPlaceInZone(String zoneName) {
        Zone zone = findZone(zoneName);
        return zone == null ? null : zone.findFreePlace();
    }

    // --- сеансы ----------------------------------------------------------------

    // ОткрытьСеанс(клиент, место, минуты) : Сеанс. Проверяет правила 1, 2, 5;
    // «место свободно и исправно» живёт в Place.isFree (правила 1 и 4).
    public Session openSession(Client client, Place place, int plannedMinutes) {
        if (client == null || !clients.contains(client)) {
            throw new ClubException("клиента нет в картотеке — сначала завести (UC-1, расширение 1a)");
        }
        if (place == null) {
            throw new ClubException("место не найдено");
        }
        if (plannedMinutes <= 0) {
            throw new InvalidDurationException(plannedMinutes); // правило 5
        }
        if (activeSessionOf(client) != null) {
            throw new ClubException("у клиента «" + client.name() + "» уже есть активный сеанс (правило 2)");
        }
        if (!place.isFree()) {
            throw new ClubException("место №" + place.number() + " недоступно: " + place.state()
                    + " (правила 1 и 4)");
        }
        // «include» «Рассчитать оплату по тарифу»: предварительный расчёт
        // клиенту на этапе открытия (полиморфный вызов тарифа места)
        Money estimate = place.tariff().cost(plannedMinutes);
        System.out.println("  [тариф] предварительный расчёт за " + plannedMinutes + " мин: " + estimate);
        Session session = new Session(nextSessionId++, client, place, now);
        sessions.add(session);
        place.take(session); // «Свободно» -> «Занято»
        System.out.println("  [сеанс] №" + session.id() + " открыт: " + client.name()
                + " на месте №" + place.number() + " с " + now);
        return session;
    }

    // Правило 2: у клиента не более одного активного сеанса — поиск активного
    private Session activeSessionOf(Client client) {
        return sessions.stream()
                .filter(s -> s.isActive() && s.client() == client)
                .findFirst()
                .orElse(null);
    }

    public Session findSession(int id) {
        return sessions.stream().filter(s -> s.id() == id).findFirst().orElse(null);
    }

    public List<Session> sessions() {
        return List.copyOf(sessions);
    }

    // Активные сеансы (для меню «завершить сеанс»)
    public List<Session> activeSessions() {
        return sessions.stream().filter(Session::isActive).toList();
    }

    // Завершить сеанс (UC-3, шаги 2 и 6): фиксирует фактическое время,
    // рассчитывает оплату и освобождает место. Возвращает сумму к оплате.
    public Money finishSession(Session session) {
        if (session == null || !sessions.contains(session)) {
            throw new ClubException("сеанс не найден в клубе");
        }
        session.finish(now);       // правило 5: момент строго позже начала
        session.place().release(); // «Занято» -> «Свободно»
        Money amount = session.cost();
        System.out.println("  [сеанс] №" + session.id() + " завершён: " + session.start() + ".." + now
                + ", длительность " + session.durationMinutes() + " мин, к оплате " + amount);
        return amount;
    }

    // ВнестиОплату(сеанс, ...) : Деньги — приём оплаты в выручку клуба.
    // Способ оплаты — объект поведения (sealed-интерфейс Payment): наличные,
    // карта (вторичный актёр «Платёжный терминал») или списание с депозита.
    // Не удалось оплатить — сеанс остаётся неоплаченным: это долг (UC-3, 4a).
    public Money takePayment(Session session, Payment payment) {
        if (session == null || !sessions.contains(session)) {
            throw new ClubException("сеанс не найден в клубе");
        }
        if (session.isActive()) {
            throw new ClubException("сеанс №" + session.id() + " ещё активен — сначала завершить");
        }
        if (session.isPaid()) {
            throw new ClubException("сеанс №" + session.id() + " уже оплачен");
        }
        Money amount = session.cost();
        try {
            Money received = PayDesk.charge(payment, amount, session.client());
            revenueByZone.merge(session.place().zone().name(), received, Money::plus);
            session.markPaid();
            System.out.println("  [оплата] сеанс №" + session.id() + ": " + received
                    + " -> выручка зоны «" + session.place().zone().name() + "»");
            return received;
        } catch (ClubException e) {
            // UC-3, расширение 4a: клиент отказался/не смог оплатить
            System.out.println("  [долг] сеанс №" + session.id() + " НЕ оплачен: " + e.getMessage());
            return Money.ofRubles(0);
        }
    }

    // Удержать стоимость повреждения («extend» UC-3, условие: обнаружено
    // повреждение оборудования). Система сама РАСЧИТЫВАЕТ удержание:
    // стоимость часа простоя по тарифу места — сломанное место не приносит
    // выручку. Шаг 3a3: удержание из баланса клиента; не хватило — в долги.
    public Money chargeDamage(Place place, Client client) {
        Money damage = place.tariff().cost(60);
        boolean collected = client.withdraw(damage);
        if (collected) {
            revenueByZone.merge(place.zone().name(), damage, Money::plus);
            System.out.println("  [повреждение] удержано " + damage + " из баланса " + client.name());
        } else {
            uncollectedCharges.merge(client.name(), damage, Money::plus);
            System.out.println("  [повреждение] на балансе " + client.name() + " нет " + damage
                    + " — удержание отнесено к долгам");
        }
        return damage;
    }

    public List<Session> unpaidSessions() {
        return sessions.stream().filter(s -> !s.isActive() && !s.isPaid()).toList();
    }

    // --- поломки и ремонт (UC-5 и UC «Выполнить ремонт места») ------------------

    // ЗарегистрироватьПоломку(место, причина) : ЗаявкаНаРемонт.
    // Если на месте шёл сеанс — досрочно закрывается по фактическому времени
    // (расширение 2a UC-5; правило 7 соблюдено: сначала сеанс, потом поломка).
    public RepairTicket registerBreakdown(Place place, String reason) {
        if (place == null) {
            throw new ClubException("место не найдено");
        }
        Session active = place.currentSession();
        if (active != null) {
            active.finish(now);
            place.release();
            System.out.println("  [поломка] сеанс №" + active.id() + " закрыт ДОСРОЧНО ("
                    + active.durationMinutes() + " мин, к оплате " + active.cost()
                    + ") — клиенту предложат другое место");
        }
        RepairTicket ticket = place.markBroken(reason);
        System.out.println("  [поломка] место №" + place.number() + ": " + reason + " -> " + ticket);
        return ticket;
    }

    // Передать место в ремонт: заявку забирает техник («Сломано» -> «В ремонте»)
    public void sendToRepair(Place place) {
        RepairTicket ticket = place.openTicket();
        if (ticket == null) {
            throw new ClubException("открытой заявки у места №" + place.number() + " нет");
        }
        place.sendToRepair();
        System.out.println("  [ремонт] заявка передана технику: " + ticket);
    }

    // Выполнить ремонт места (актёр Техник): заявка закрывается,
    // место возвращается в «Свободно» и снова выдаётся клиентам
    public void finishRepair(Place place) {
        RepairTicket ticket = place.openTicket();
        if (ticket == null) {
            throw new ClubException("открытой заявки у места №" + place.number() + " нет");
        }
        ticket.close();
        place.finishRepair();
        System.out.println("  [ремонт] место №" + place.number() + " снова исправно, заявка закрыта");
    }

    public List<RepairTicket> allTickets() {
        return zones.stream()
                .flatMap(z -> z.places().stream())
                .flatMap(p -> p.tickets().stream())
                .toList();
    }

    // --- брони (UC «Забронировать место», сценарий С-2) ---------------------------

    public Booking book(Client client, Place place, ClubTime start, ClubTime end) {
        if (client == null || !clients.contains(client)) {
            throw new ClubException("клиента нет в картотеке");
        }
        if (place == null) {
            throw new ClubException("место не найдено");
        }
        if (!start.isAfter(now)) {
            throw new ClubException("бронь только на будущее время (правило 8): сейчас " + now);
        }
        // Правило 3: у места не должно быть пересекающихся незакрытых броней.
        // Проверяем ДО создания брони — конфликтная бронь вообще не рождается.
        boolean clash = bookings.stream()
                .filter(b -> b.place() == place && !b.isClosed())
                .anyMatch(b -> start.minutes() < b.end().minutes() && b.start().minutes() < end.minutes());
        if (clash) {
            throw new AlreadyBookedException(place, "интервал " + start + "–" + end
                    + " пересекается с существующей бронью");
        }
        Booking booking = new Booking(nextBookingId++, client, place, start, end);
        bookings.add(booking);
        System.out.println("  [бронь] №" + booking.id() + ": " + client.name() + ", место №"
                + place.number() + ", " + start + "–" + end);
        return booking;
    }

    // Подтвердить приход (С-2, шаги 5–6): бронь закрывается, по ней открывается
    // сеанс на забронированном месте до конца интервала
    public Session confirmArrival(int bookingId) {
        Booking booking = findBooking(bookingId);
        if (booking == null) {
            throw new NotBookedException(bookingId); // подтверждать нечего
        }
        booking.confirm();
        int plannedMinutes = Math.max(1, booking.end().minus(now));
        Session session = openSession(booking.client(), booking.place(), plannedMinutes);
        booking.close(); // шаг 6: на месте открыт сеанс — бронь закрыта
        removeFromWaitingList(booking.client().name()); // клиент дождался
        return session;
    }

    public Booking findBooking(int id) {
        return bookings.stream().filter(b -> b.id() == id).findFirst().orElse(null);
    }

    public List<Booking> bookings() {
        return List.copyOf(bookings);
    }

    // --- лист ожидания (LinkedList, ЛР7) -------------------------------------------

    public void addToWaitingList(String guest) {
        waitingList.addLast(guest); // в хвост: быстрая операция LinkedList
        waitingListHook.accept(guest);
    }

    public boolean removeFromWaitingList(String guest) {
        return waitingList.remove(guest);
    }

    public String serveNextWaitingGuest() {
        return waitingList.isEmpty() ? "" : waitingList.removeFirst(); // из головы
    }

    public List<String> waitingSlice(int from, int to) {
        return waitingList.subList(from, to); // «взгляд» без копирования (аналог span)
    }

    public int waitingCount() {
        return waitingList.size();
    }

    public List<String> waitingList() {
        return List.copyOf(waitingList);
    }

    public void setWaitingListHook(Consumer<String> hook) {
        waitingListHook = hook;
    }

    // --- выручка и отчёты -----------------------------------------------------------

    public Map<String, Money> revenue() {
        return revenueByZone;
    }

    public Money totalRevenue() {
        return revenueByZone.values().stream()
                .reduce(Money.ofRubles(0), Money::plus);
    }

    public Map<String, Money> uncollectedCharges() {
        return uncollectedCharges;
    }

    public void printZones() {
        System.out.println("  Фонд клуба «" + name + "», время " + now + ":");
        for (Zone zone : zones) {
            System.out.println("  " + zone);
            for (Place place : zone.places()) {
                System.out.println("    " + place.describe());
            }
        }
    }

    public void printClients() {
        System.out.println("  Картотека («Вести картотеку клиентов»):");
        for (Client client : clients) {
            System.out.println("    " + client);
        }
    }

    public void printSessions() {
        System.out.println("  Сеансы:");
        for (Session session : sessions) {
            System.out.println("    " + session);
        }
    }

    public void printBookings() {
        System.out.println("  Брони:");
        for (Booking booking : bookings) {
            System.out.println("    " + booking);
        }
    }

    public void printTickets() {
        System.out.println("  Заявки на ремонт:");
        for (RepairTicket ticket : allTickets()) {
            System.out.println("    " + ticket);
        }
    }

    public String title() {
        return name;
    }
}
