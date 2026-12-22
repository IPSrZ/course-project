// Сеанс — период игры одного клиента на одном месте (диаграмма классов:
// направленные ассоциации Сеанс -> Клиент и Сеанс -> Место, * — 1).
// Ведёт сеанс от открытия до завершения; оплату считает по тарифу МЕСТА
// (правило 6), делегируя расчёт полиморфному тарифу.
public final class Session {
    private final int id;
    private final Client client;  // сеанс принадлежит ровно одному клиенту
    private final Place place;    // сеанс проходит ровно на одном месте
    private final ClubTime start; // начало {readOnly}
    private ClubTime end;         // конец: заполняется при завершении
    private boolean active = true;
    private boolean paid = false; // отметка об оплате: неоплаченный сеанс = долг

    public Session(int id, Client client, Place place, ClubTime start) {
        this.id = id;
        this.client = client;
        this.place = place;
        this.start = start;
    }

    // Завершить(момент): момент обязан быть СТРОГО позже начала —
    // иначе получилась бы нулевая или отрицательная длительность (правило 5)
    public void finish(ClubTime moment) {
        if (!active) {
            throw new ClubException("сеанс №" + id + " уже завершён");
        }
        if (!moment.isAfter(start)) {
            throw new InvalidDurationException(moment.minus(start));
        }
        end = moment;
        active = false;
    }

    // Длительность() : int {query} — целое число минут, больше нуля (правило 5)
    public int durationMinutes() {
        if (active) {
            throw new ClubException("сеанс №" + id + " ещё идёт — длительность не зафиксирована");
        }
        return end.minus(start);
    }

    // Стоимость() : Деньги {query}. Сеанс НЕ знает, поминутный тариф у места
    // или почасовой — вызывает абстрактную операцию тарифа (полиморфизм).
    public Money cost() {
        return place.tariff().cost(durationMinutes());
    }

    public void markPaid() {
        if (paid) {
            throw new ClubException("сеанс №" + id + " уже оплачен");
        }
        paid = true;
    }

    public boolean isActive() {
        return active;
    }

    public boolean isPaid() {
        return paid;
    }

    public int id() {
        return id;
    }

    public Client client() {
        return client;
    }

    public Place place() {
        return place;
    }

    public ClubTime start() {
        return start;
    }

    public ClubTime end() {
        return end;
    }

    @Override
    public String toString() {
        return "Сеанс №" + id + ": " + client.name() + " на месте №" + place.number()
                + ", " + start + ".." + (end == null ? "…" : end)
                + (active ? " — активен" : paid ? " — оплачен" : " — НЕ оплачен (долг)");
    }
}
