// Бронь — резерв места на интервал времени (диаграмма классов: направленные
// ассоциации Бронь -> Место и Бронь -> Клиент, * — 1). Правило 3 «брони
// одного места не пересекаются» клуб проверяет через ПересекаетсяС(),
// правило 8 «бронь только на будущее» — при создании брони.
public final class Booking {
    private final int id;
    private final Client client;
    private final Place place;
    private final ClubTime start; // начало интервала {readOnly}
    private final ClubTime end;   // конец интервала {readOnly}
    private boolean confirmed = false;
    private boolean closed = false;

    // package-private: брони создаёт клуб (операция Забронировать место)
    Booking(int id, Client client, Place place, ClubTime start, ClubTime end) {
        if (!end.isAfter(start)) {
            throw new InvalidDurationException(end.minus(start)); // интервал пустой или «наоборот»
        }
        this.id = id;
        this.client = client;
        this.place = place;
        this.start = start;
        this.end = end;
    }

    // ПересекаетсяС(бронь) : bool {query}. Интервалы [s1,e1) и [s2,e2)
    // пересекаются, когда начало каждого раньше конца другого.
    public boolean overlaps(Booking other) {
        return start.minutes() < other.end.minutes() && other.start.minutes() < end.minutes();
    }

    // Приход подтверждён (ПодтвердитьПриход)
    public void confirm() {
        if (closed) {
            throw new ClubException("бронь №" + id + " уже закрыта");
        }
        if (confirmed) {
            throw new ClubException("приход по брони №" + id + " уже подтверждён");
        }
        confirmed = true;
    }

    // Закрыть(): бронь закрывается, когда по ней открыт сеанс (С-2, шаг 6)
    public void close() {
        if (closed) {
            throw new ClubException("бронь №" + id + " уже закрыта");
        }
        closed = true;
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

    public boolean isConfirmed() {
        return confirmed;
    }

    public boolean isClosed() {
        return closed;
    }

    @Override
    public String toString() {
        return "Бронь №" + id + ": " + client.name() + ", место №" + place.number()
                + ", " + start + "–" + end
                + (closed ? " — закрыта" : confirmed ? " — подтверждена" : " — ожидает");
    }
}
