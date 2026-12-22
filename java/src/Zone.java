import java.util.ArrayList;
import java.util.List;

// Зона — часть зала одного класса (основная, VIP, зона приставок).
// Связь «Зона — Место» — АГРЕГАЦИЯ 1 — 1..*: место можно перенести в другую
// зону, и расформирование зоны места не уничтожает — место живёт дольше
// зоны, поэтому не композиция (обоснование из задания 3).
// У зоны свой уровень комфорта: чем он выше, тем дороже игра.
public final class Zone {
    private final String name; // название {readOnly}
    private final int comfort; // уровень комфорта
    private final List<Place> places = new ArrayList<>();

    public Zone(String name, int comfort) {
        if (name == null || name.isBlank()) {
            throw new ClubException("название зоны не может быть пустым");
        }
        this.name = name.trim();
        this.comfort = comfort;
    }

    // package-private: место само регистрируется в зоне своим конструктором
    void addPlace(Place place) {
        if (!places.contains(place)) {
            places.add(place);
        }
    }

    // НайтиСвободноеМесто() : Место [0..1] {query}. «Не нашли» — нормальный
    // результат, не ошибка: клуб сообщит отказ и предложит альтернативу.
    public Place findFreePlace() {
        return places.stream().filter(Place::isFree).findFirst().orElse(null);
    }

    public String name() {
        return name;
    }

    public int comfort() {
        return comfort;
    }

    public List<Place> places() {
        return List.copyOf(places);
    }

    @Override
    public String toString() {
        return name + " (комфорт " + comfort + ", мест: " + places.size() + ")";
    }
}
