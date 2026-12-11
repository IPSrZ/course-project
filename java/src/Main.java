import java.util.Arrays;

public class Main {

    // LR5 п.2: функция работает ЧЕРЕЗ ИНТЕРФЕЙС и не знает конкретных классов.
    // Подойдёт любой класс, реализующий Bookable, — хоть будущий.
    private static void serveBooking(Bookable unit, String visitor) {
        unit.bookFor(visitor); // вызов по контракту: как бронировать, знает сам объект
        System.out.println("  [обслуживание] занято? " + (unit.isBooked() ? "да" : "нет")
                + " — функции известен только Bookable");
    }

    // LR5 п.4: проверка типа во время выполнения. Через BaseEquipment нельзя понять,
    // умеет ли единица бронироваться — спрашиваем сам объект через instanceof.
    private static void bookIfPossible(BaseEquipment item, String visitor) {
        if (item instanceof Bookable bookable) {
            bookable.bookFor(visitor);
        } else {
            System.out.println("  [бронь] " + item.getTitle()
                    + ": бронирование не поддерживается — игра только на месте");
        }
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Интерфейс Bookable: код работает через контракт ===");
        GamingPC pc = new GamingPC("PC-01", new Zone("A-1"), "RTX-4060", 16);
        GameConsole console = new GameConsole("Console-01", new Zone("A-1"),
                "PlayStation 5", 2, "PS5-2024-A1");

        serveBooking(pc, "Иванов");      // GamingPC, но функция этого не знает
        serveBooking(console, "Петров"); // GameConsole — тот же контракт

        Bookable asInterface = console;  // переменная ТИПА ИНТЕРФЕЙСА
        System.out.println("  [обслуживание] занято через Bookable? "
                + (asInterface.isBooked() ? "да" : "нет"));
        asInterface.cancelBooking();     // снятие брони через тот же контракт
        System.out.println("  -- serveBooking не упоминает GamingPC/GameConsole: --");
        System.out.println("  -- контракт реализуют два класса, появится третий — заработает --");

        System.out.println("\n=== 2. Множественное наследование: extends + implements ===");
        GamingPC pc2 = new GamingPC("PC-02", new Zone("B-1"), "RX-6600", 32);
        ArcadeMachine arcade = new ArcadeMachine("Arcade-02", new Zone("B-2"), 40);
        System.out.println("  " + pc2.describe());
        System.out.println("  " + arcade.describe());
        System.out.println("  -- ArcadeMachine наследует ТОЛЬКО BaseEquipment: без Bookable --");
        System.out.println("  -- в Java один класс-родитель + сколько угодно интерфейсов --");

        System.out.println("\n=== 3. Раннее и позднее связывание ===");
        BaseEquipment item = new GamingPC("PC-03", new Zone("C-1"), "RTX-4070", 16);
        // final-метод: переопределить нельзя, версия всегда базовая — раннее связывание
        System.out.println("  item.category(): " + item.category()
                + " <- раннее (final-метод базы)");
        // обычный метод в Java виртуален: выбирается по типу объекта — позднее
        System.out.println("  item.describe(): " + item.describe());
        System.out.println("    <- позднее (объект: GamingPC)");
        // static-методы связываются рано, по типу выражения при компиляции:
        System.out.println("  BaseEquipment.kind(): " + BaseEquipment.kind());
        System.out.println("  GamingPC.kind():      " + GamingPC.kind());
        System.out.println("  item.kind():          " + item.kind()
                + " <- по типу ССЫЛКИ (BaseEquipment), не объекта!");
        System.out.println("  -- раннее связывание в Java: static, private и final методы --");

        System.out.println("\n=== 4. Проверка типа: instanceof ===");
        bookIfPossible(pc2, "Гость");      // Bookable есть
        bookIfPossible(console, "Гость");  // Bookable есть
        bookIfPossible(arcade, "Гость");   // Bookable НЕТ — отказ
        System.out.println("  -- цепочка if/else по конкретным типам здесь была бы --");
        System.out.println("  -- запахом: различие поведения — в виртуальном методе --");

        System.out.println("\n=== 5. Стандартный интерфейс Comparable ===");
        BaseEquipment[] fund = {
            new GamingPC("Скоростной ПК", new Zone("D-1"), "RTX-4090", 24),
            new ArcadeMachine("Автомат с гонками", new Zone("D-2"), 40),
            new GameConsole("Консоль зала", new Zone("D-1"), "Xbox Series X", 4, "XSX-2024-B7"),
            new GamingPC("Бюджетный ПК", new Zone("D-1"), "RX-6600", 16),
        };
        Arrays.sort(fund); // сортировка знает только о Comparable<BaseEquipment>
        for (BaseEquipment unit : fund) {
            System.out.println("  " + unit.getTitle() + " (инв#" + unit.getInventoryNumber() + ")");
        }
        System.out.println("  -- отсортировано по названию: compareTo вернул <0 / 0 / >0 --");

        System.out.println("\n=== 6. Конфигурирование: объект поведения — правило оплаты ===");
        GamingPC pcPay = new GamingPC("PC-06", new Zone("E-1"), "RTX-4090", 24);
        // статическое конфигурирование: политика создана вместе с объектом
        System.out.println("  правило: " + pcPay.pricingName());
        System.out.println("  90 мин при 150 руб/час: " + pcPay.chargeFor(90) + " руб");
        // динамическое конфигурирование: подмена политики во время работы
        pcPay.setPricing(new HourlyRoundedBilling());
        System.out.println("  правило: " + pcPay.pricingName());
        System.out.println("  90 мин при 150 руб/час: " + pcPay.chargeFor(90) + " руб");
        pcPay.setPricing(new FixedRateBilling(350));
        System.out.println("  правило: " + pcPay.pricingName());
        System.out.println("  90 мин при 150 руб/час: " + pcPay.chargeFor(90) + " руб");
        System.out.println("  -- объект тот же, минуты те же, поведение разное: правило --");
        System.out.println("  -- живёт в объекте-политике, класс единицы не менялся --");

        System.out.println("\n=== 7. Исключения и finally ===");
        try { // защищённый блок: несколько проверок правил подряд
            pcPay.bookFor("Иванов"); // успех — правило позволяет
            pcPay.bookFor("Петров"); // нарушение: уже занят -> throw
        } catch (AlreadyBookedException e) { // частный тип — ПЕРВЫМ
            System.out.println("  перехвачено: " + e.getMessage() + " — Петров в листе ожидания");
        } catch (ClubException e) { // общий доменный — позже
            System.out.println("  перехвачено (ClubException): " + e.getMessage());
        } finally { // выполнится при ЛЮБОМ исходе
            System.out.println("  [finally] попытка бронирования записана в журнал");
        }

        try {
            pcPay.cancelBooking(); // успех: снимаем бронь Иванова
            pcPay.cancelBooking(); // нарушение: снимать нечего -> throw
        } catch (NotBookedException e) {
            System.out.println("  перехвачено: " + e.getMessage());
        } catch (ClubException e) {
            System.out.println("  перехвачено (ClubException): " + e.getMessage());
        } finally {
            System.out.println("  [finally] попытка снятия брони записана в журнал");
        }

        try {
            pcPay.chargeFor(-30); // нарушение логики: отрицательная длительность
        } catch (InvalidDurationException e) {
            System.out.println("  перехвачено: " + e.getMessage());
        } finally {
            System.out.println("  [finally] расчёт стоимости записан в журнал");
        }
        System.out.println("  -- finally выполняется и после успеха, и после исключения --");
        System.out.println("  -- пустых catch нет, каждый обработчик знает, что делать --");

        System.out.println("\n=== done ===");
    }
}
