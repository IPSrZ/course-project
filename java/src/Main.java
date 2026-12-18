import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Контейнеры: ArrayList (фонд), LinkedList (ожидание), TreeMap (выручка) ===");
        Club club = new Club();
        club.add(new GamingPC("PC-01", new Zone("A-1"), "RTX-4060", 16));
        club.add(new GameConsole("Console-01", new Zone("A-1"), "PlayStation 5", 2, "PS5-2024-A1"));
        club.add(new GamingPC("PC-02", new Zone("B-1"), "RX-6600", 32));
        club.add(new ArcadeMachine("Arcade-01", new Zone("B-2"), 40));
        club.add(new GameConsole("Console-02", new Zone("B-2"), "Xbox Series X", 4, "XSX-2024-B3"));
        System.out.println("  ArrayList<BaseEquipment>: " + club.count()
                + " единиц ТРЁХ разных типов (базовый тип хранит наследников)");
        club.printFund();

        // Занятая единица -> гость в LinkedList лист ожидания (аналог std::list)
        club.book("Console-01", "Иванов");
        club.book("Console-01", "Петров"); // занято -> в очередь
        System.out.println("  в листе ожидания: " + club.waitingCount() + " гость(ей)");
        System.out.println("  обслужили с фронта очереди: " + club.serveNextWaitingGuest());

        // TreeMap: ключи (зоны) хранятся отсортированными — аналог std::map
        club.addRevenue("A-1", Money.ofRubles(225));
        club.addRevenue("B-1", Money.ofRubles(150));
        club.addRevenue("A-1", Money.ofRubles(100));
        System.out.println("  выручка по зонам (TreeMap сортирует ключи сам): " + club.revenue());

        // Массив T[] — аналог std::array; subList — «взгляд» без копирования, аналог std::span
        Integer[] dayDurations = {60, 90, 30};
        BaseEquipment pc = club.find("PC-01");
        System.out.println("  PC-01, сеансы дня " + Arrays.toString(dayDurations) + ": "
                + club.totalForDurations(pc, Arrays.asList(dayDurations)));
        List<Integer> evening = new ArrayList<>(List.of(45, 60, 90, 120));
        System.out.println("  вечерние (subList 0..2, копия НЕ создавалась): "
                + club.totalForDurations(pc, evening.subList(0, 2)));

        System.out.println("\n=== 2. Алгоритмы: sort, min/max, find ===");
        club.sortByTitle(); // list.sort(Comparator) — аналог std::sort
        System.out.println("  после сортировки по названию:");
        club.printFund();
        BaseEquipment cheapest = club.cheapest(); // stream().min
        System.out.println("  самый дешёвый: " + cheapest.getTitle()
                + " (" + cheapest.hourlyRate() + " руб/час)");
        BaseEquipment priciest = club.mostExpensive(); // stream().max
        System.out.println("  самый дорогой: " + priciest.getTitle()
                + " (" + priciest.hourlyRate() + " руб/час)");
        BaseEquipment byNumber = club.find(3); // filter + findFirst — аналог find_if
        System.out.println("  инв#3 -> " + byNumber.getTitle());

        System.out.println("\n=== 3. Фильтрация, копирование, удаление ===");
        System.out.println("  есть забронированные? " + club.hasBookedUnits()); // anyMatch
        List<String> booked = club.bookedUnitCards(); // filter + map + toList
        System.out.println("  забронированные (копия списка описаний):");
        for (String card : booked) {
            System.out.println("    " + card);
        }
        System.out.println("  дорогие (тариф >= 100), stream().filter:");
        for (String card : club.expensiveCards(100)) {
            System.out.println("    " + card);
        }
        List<Integer> durations = new ArrayList<>(List.of(60, 0, 90, 0, 30));
        durations.removeIf(m -> m == 0); // аналог remove_if + erase
        System.out.println("  длительности без нулей (removeIf): " + durations);
        boolean removed = club.removeByTitle("Arcade-01");
        System.out.println("  Arcade-01 удалён (removeIf): " + removed + ", осталось единиц: " + club.count());

        System.out.println("\n=== 4. sealed + record + switch: одна оплата, три формы ===");
        Payment first = new CashPayment(Money.ofRubles(225));
        Payment second = new CardPayment("4276 **** **** 0042", new Money(350, 0));
        Payment third = new DebtPayment("Иванов", new Money(1102, 0));
        Money got1 = PayDesk.process(first);
        Money got2 = PayDesk.process(second);
        Money got3 = PayDesk.process(third);
        club.addRevenue("A-1", got1);
        club.addRevenue("B-2", got2);
        club.addRevenue("A-1", got3);
        System.out.println("  выручка после оплат: " + club.revenue());
        System.out.println("  всего: " + club.totalRevenue());
        System.out.println("  -- switch покрыл ВСЕ варианты sealed-интерфейса, default не нужен --");

        System.out.println("\n=== 5. Захват: только «эффективно финальные» переменные ===");
        final int discount = 10;
        java.util.function.Supplier<Integer> byValue = () -> discount;
        // discount = 25;  // НЕ СКОМПИЛИРУЕТСЯ: переменная захвачена лямбдой,
        //                 // компилятор требует effectively final
        System.out.println("  лямбда захватила discount=" + byValue.get()
                + "; изменить её после захвата нельзя (закомментированная строка)");
        int updated = 25; // обход: НОВАЯ переменная — старая лямбда её не видит
        java.util.function.Supplier<Integer> again = () -> updated;
        System.out.println("  новая лямбда над updated=" + again.get()
                + " — в Java лямбда не видит чужих изменений");
        System.out.println("  -- в C# лямбда захватывает САМУ переменную и видит изменения; --");
        System.out.println("  -- в Java захват по значению «эффективно финальной» --");

        System.out.println("\n=== 6. Захват this: лямбда знает СВОЙ клуб ===");
        java.util.function.Predicate<String> busy = club.titleMatcher();
        System.out.println("  titleMatcher: \"PC-01\" занят? " + busy.test("PC-01"));
        System.out.println("  titleMatcher: \"PC-99\" занят? " + busy.test("PC-99"));
        System.out.println("  -- лямбда неявно захватила this и вызывает find ЭТОГО клуба --");

        System.out.println("\n=== 7. Поведение в поле (Function/Consumer) — подмена ===");
        club.book("Console-01", "Сидоров"); // занято -> старый хук (уведомление)
        club.setWaitingListHook(guest ->
                System.out.println("  [смс] " + guest + ", мы перезвоним, когда освободится место"));
        club.book("Console-01", "Фёдоров"); // занято -> НОВЫЙ хук (смс)
        System.out.println("  в листе ожидания: " + club.waitingCount()
                + "; класс Club НЕ менялся — заменили только лямбду в поле");
        System.out.println("  -- сравните с объектом поведения ЛР5 (PricingPolicy): там --");
        System.out.println("  -- интерфейс с 2 методами и состоянием, здесь одна функция --");

        System.out.println("\n=== 8. Обобщённой лямбды в Java нет: заменяет обобщённый метод ===");
        List<Integer> numbers = List.of(150, 100, 80);
        List<String> titles = List.of("PC-01", "Console-01", "PC-02");
        printAll(numbers); // одна и та же обобщённая МЕТОД-функция
        printAll(titles);  // для разных типов
        System.out.println("  -- в C++ это была бы лямбда с auto; в Java — обобщённый метод --");

        System.out.println("\n=== done ===");
    }

    // Аналог обобщённой лямбды C++ ([](const auto& x){...}): обобщённый метод
    private static <T> void printAll(List<T> items) {
        System.out.print("   ");
        for (T item : items) {
            System.out.print(item + " | ");
        }
        System.out.println();
    }
}
