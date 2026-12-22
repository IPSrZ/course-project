// Заявка на ремонт — класс с диаграммы. Связь «Место -> ЗаявкаНаРемонт» —
// КОМПОЗИЦИЯ 1 — 0..*: заявка рождается при поломке конкретного места
// (создаёт её сам Place в markBroken) и хранится в его истории; отдельно
// от места не существует. До первой поломки заявок нет — отсюда 0..*.
public final class RepairTicket {
    private static int lastId = 0; // статический счётчик: один на все заявки клуба

    private final int id;
    private final Place place;   // заявка относится ровно к одному месту
    private final String reason; // причина поломки
    private boolean open;        // открыта = ремонт ещё не выполнен

    // package-private: создать заявку может только Place (владелец-композитор)
    RepairTicket(Place place, String reason) {
        this.id = ++lastId;
        this.place = place;
        this.reason = (reason == null || reason.isBlank()) ? "причина не указана" : reason.trim();
        this.open = true;
    }

    // Закрыть() : закрыть можно только открытую заявку — повторное закрытие
    // нарушало бы историю ремонта
    public void close() {
        if (!open) {
            throw new ClubException("заявка №" + id + " уже закрыта");
        }
        open = false;
    }

    // Выполнена() : bool {query}
    public boolean isDone() {
        return !open;
    }

    public boolean isOpen() {
        return open;
    }

    public Place place() {
        return place;
    }

    public String reason() {
        return reason;
    }

    public int id() {
        return id;
    }

    @Override
    public String toString() {
        return "Заявка №" + id + " [место №" + place.number() + "] «" + reason + "» — "
                + (open ? "открыта" : "выполнена");
    }
}
