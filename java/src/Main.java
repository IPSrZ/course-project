import java.util.ArrayList;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Перегрузка методов: find по названию и по номеру ===");
        Club club = new Club();
        club.add(new GamingPC("PC-01", new Zone("A-1"), "RTX-4060", 16));
        club.add(new GameConsole("Console-01", new Zone("A-1"), "PlayStation 5", 2, "PS5-2024-A1"));
        club.add(new ArcadeMachine("Arcade-01", new Zone("B-2"), 40));

        BaseEquipment byTitle = club.find("Console-01"); // версия find(String)
        BaseEquipment byNumber = club.find(1);           // версия find(int)
        BaseEquipment missing = club.find("Автомат с газировкой");
        System.out.println("  [по названию] \"Console-01\" -> инв#" + byTitle.getInventoryNumber());
        System.out.println("  [по номеру] 1 -> " + byNumber.getTitle());
        System.out.println("  [не нашли] -> " + missing + " (null — нормальный результат поиска)");
        System.out.println("  -- одно ИМЯ, два набора ПАРАМЕТРОВ: версию выбрал компилятор --");

        System.out.println("\n=== 2. Money: методы вместо операторов (их в Java нет) ===");
        GamingPC pc = new GamingPC("PC-02", new Zone("A-3"), "RTX-4060", 16);
        Money session = Money.ofRubles(pc.chargeFor(90)); // 90 мин при 150 руб/час = 225
        Money fee = new Money(50, 50);
        System.out.println("  сеанс 90 мин: " + session);
        Money total = session.plus(fee);                  // вместо operator+
        System.out.println("  plus(сбор " + fee + ") -> " + total);
        Money fourVisits = total.times(4);                // вместо operator*
        System.out.println("  times(4 визита) -> " + fourVisits);
        System.out.println("  session.equals(new Money(225,0)): " + session.equals(new Money(225, 0)));
        System.out.println("  session.compareTo(total) < 0: " + (session.compareTo(total) < 0));
        System.out.println("  -- в Java операторы не перегружаются: сложение выражается --");
        System.out.println("  -- методом plus(), сравнение — equals/compareTo из ЛР4/ЛР5 --");

        System.out.println("\n=== 3. Пакетный доступ — ближайший аналог friend ===");
        Money a = new Money(100, 0);
        Money b = new Money(20, 50);
        System.out.println("  MoneyMath.plus(" + a + ", " + b + ") = " + MoneyMath.plus(a, b));
        System.out.println("  " + a + " + сбор " + b + ", 3 визита: "
                + MoneyMath.receipt(a, b, 3));
        System.out.println("  -- MoneyMath не метод Money, но читает её поля: поля --");
        System.out.println("  -- объявлены без модификатора (доступ в пределах пакета) --");
        System.out.println("  -- friend точечнее: доступ конкретной функции; пакетный --");
        System.out.println("  -- доступ достаётся сразу всему пакету --");

        System.out.println("\n=== 4. Обобщённый метод <T extends Number> ===");
        List<Integer> rates = new ArrayList<>();
        rates.add(150);
        rates.add(100);
        rates.add(80);
        System.out.println("  тарифы " + rates + " -> средний: " + Stats.average(rates));
        List<Double> hours = new ArrayList<>();
        hours.add(1.5);
        hours.add(2.0);
        hours.add(0.5);
        System.out.println("  часы " + hours + " -> среднее: " + Stats.average(hours));
        System.out.println("  -- один метод обслуживает разные числовые типы: ограничение --");
        System.out.println("  -- T extends Number даёт doubleValue() внутри --");

        System.out.println("\n=== 5. Обобщённый класс BookingDesk<T extends BaseEquipment> ===");
        BookingDesk<GamingPC> pcDesk =
                new BookingDesk<>(new GamingPC("PC-03", new Zone("C-1"), "RX-7600", 16));
        BookingDesk<GameConsole> consoleDesk = new BookingDesk<>(
                new GameConsole("Console-03", new Zone("C-1"), "Xbox Series X", 4, "XSX-2024-C2"));
        BookingDesk<ArcadeMachine> arcadeDesk =
                new BookingDesk<>(new ArcadeMachine("Arcade-03", new Zone("C-2"), 60));

        pcDesk.tryBook("Иванов");      // Bookable реализован — бронь прошла
        consoleDesk.tryBook("Петров"); // тот же контракт
        arcadeDesk.tryBook("Гость");   // Bookable НЕТ — отказ (проверка instanceof)
        System.out.println("  карточка ПК: " + pcDesk.card());
        System.out.println("  60 мин на ПК: " + pcDesk.chargeFor(60) + " руб");
        System.out.println("  тариф ПК < тарифа приставки? " + pcDesk.rateIsLowerThan(consoleDesk.unit()));
        System.out.println("  тариф автомата < тарифа ПК?      " + arcadeDesk.rateIsLowerThan(pcDesk.unit()));
        System.out.println("  -- BookingDesk<String> не соберётся: String не наследник --");
        System.out.println("  -- BaseEquipment (ограничение обобщённого класса) --");

        System.out.println("\n=== done ===");
    }
}
