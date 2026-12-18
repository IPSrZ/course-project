import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Consumer;
import java.util.function.Predicate;

// LR7: хранение проекта переведено на стандартные коллекции. Каждая выбрана
// под свой сценарий доступа:
// - ArrayList (аналог std::vector) — фонд: частый доступ по индексу,
// - LinkedList (аналог std::list) — лист ожидания: быстрые вставка/удаление
//   с концов (обслуживаем «первого с фронта»),
// - TreeMap (аналог std::map) — выручка по зонам: хранит ключи
//   отсортированными, быстрый поиск по ключу.
public final class Club {
    private final ArrayList<BaseEquipment> fund = new ArrayList<>();
    private final LinkedList<String> waitingList = new LinkedList<>();
    private final TreeMap<String, Money> revenueByZone = new TreeMap<>();

    // LR7: поведение объекта в ПОЛЕ (аналог std::function из C++):
    // лямбда записана прямо в поле и заменяется методом setWaitingListHook.
    private Consumer<String> waitingListHook =
            guest -> System.out.println("  [уведомление] " + guest + " добавлен в лист ожидания");

    public void add(BaseEquipment unit) {
        fund.add(unit);
    }

    // Перегрузка из ЛР6; ручной цикл заменён потоком:
    // stream().filter(...).findFirst() — аналог std::find_if.
    public BaseEquipment find(String title) {
        return fund.stream()
                .filter(unit -> unit.getTitle().equals(title))
                .findFirst()
                .orElse(null); // «не нашли» — нормальный результат, не ошибка
    }

    public BaseEquipment find(int inventoryNumber) {
        return fund.stream()
                .filter(unit -> unit.getInventoryNumber() == inventoryNumber)
                .findFirst()
                .orElse(null);
    }

    // Бронирование через клуб: занято -> гость идёт в лист ожидания.
    public boolean book(String title, String visitor) {
        BaseEquipment unit = find(title);
        if (unit == null) {
            return false;
        }
        if (unit instanceof Bookable bookable) {
            try {
                bookable.bookFor(visitor);
                return true;
            } catch (ClubException e) { // правило нарушено: уже занято
                addToWaitingList(visitor);
                return false;
            }
        }
        System.out.println("  [клуб] " + title + ": бронирование не поддерживается");
        return false;
    }

    // --- LR7: алгоритмы -----------------------------------------------------

    // list.sort(Comparator) — аналог std::sort
    public void sortByTitle() {
        fund.sort(Comparator.comparing(BaseEquipment::getTitle));
    }

    // stream().min/max — аналог std::min_element / std::max_element
    public BaseEquipment cheapest() {
        return fund.stream()
                .min(Comparator.comparingInt(BaseEquipment::hourlyRate))
                .orElse(null);
    }

    public BaseEquipment mostExpensive() {
        return fund.stream()
                .max(Comparator.comparingInt(BaseEquipment::hourlyRate))
                .orElse(null);
    }

    // stream().anyMatch — аналог std::any_of
    public boolean hasBookedUnits() {
        return fund.stream().anyMatch(u -> u instanceof Bookable b && b.isBooked());
    }

    // stream().filter(...).toList() — аналог std::copy_if + std::transform
    public List<String> bookedUnitCards() {
        return fund.stream()
                .filter(u -> u instanceof Bookable b && b.isBooked())
                .map(BaseEquipment::describe)
                .toList();
    }

    public List<String> expensiveCards(int minRate) {
        return fund.stream()
                .filter(u -> u.hourlyRate() >= minRate)
                .map(BaseEquipment::describe)
                .toList();
    }

    // removeIf — аналог std::remove_if + erase
    public boolean removeByTitle(String title) {
        return fund.removeIf(unit -> unit.getTitle().equals(title));
    }

    // --- LR7: лист ожидания (LinkedList) -------------------------------------

    public void addToWaitingList(String guest) {
        waitingList.addLast(guest); // в хвост: быстрая операция LinkedList
        waitingListHook.accept(guest);
    }

    public String serveNextWaitingGuest() {
        return waitingList.isEmpty() ? "" : waitingList.removeFirst(); // из головы
    }

    public int waitingCount() {
        return waitingList.size();
    }

    // subList — «взгляд» без копирования, аналог std::span
    public List<String> waitingSlice(int from, int to) {
        return waitingList.subList(from, to);
    }

    // --- LR7: выручка (TreeMap) ----------------------------------------------

    public void addRevenue(String zone, Money amount) {
        revenueByZone.merge(zone, amount, Money::plus); // по ключу-зоне
    }

    public Map<String, Money> revenue() {
        return revenueByZone; // ключи TreeMap всегда отсортированы
    }

    public Money totalRevenue() {
        return revenueByZone.values().stream()
                .reduce(Money.ofRubles(0), Money::plus);
    }

    public Money totalForDurations(BaseEquipment unit, List<Integer> durations) {
        return durations.stream()
                .map(m -> Money.ofRubles(unit.chargeFor(m)))
                .reduce(Money.ofRubles(0), Money::plus);
    }

    // --- LR7: захваты и поведение ---------------------------------------------

    // Лямбда НЕЯВНО захватывает this — метод find принадлежит ЭТОМУ клубу.
    public Predicate<String> titleMatcher() {
        return title -> find(title) != null;
    }

    public void setWaitingListHook(Consumer<String> hook) {
        waitingListHook = hook; // подмена поведения без изменения класса
    }

    public int count() {
        return fund.size();
    }

    public void printFund() {
        for (BaseEquipment unit : fund) {
            System.out.println("  " + unit.describe());
        }
    }
}
