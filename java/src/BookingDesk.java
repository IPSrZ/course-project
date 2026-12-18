// LR6: обобщённый класс — аналог шаблонного класса C++ с концептом.
// Ограничение <T extends BaseEquipment>: подойдёт ТОЛЬКО наследник
// абстрактного класса из ЛР4 (в C++ то же записывается концептом
// std::derived_from<T, BaseEquipment>). BookingDesk<String> не соберётся.
public final class BookingDesk<T extends BaseEquipment> {
    private final T unit;

    public BookingDesk(T unit) {
        this.unit = unit; // владением управляет сборщик мусора (ЛР3)
    }

    // Нешаблонные (обычные) методы работают с хранимым типом T.
    public void tryBook(String visitor) {
        // В Java нет if constexpr из C++: T стирается при компиляции
        // (type erasure), поэтому «умеет ли объект бронироваться» решается
        // в РАНТАЙМЕ через instanceof — как в ЛР5.
        if (unit instanceof Bookable bookable) {
            bookable.bookFor(visitor);
        } else {
            System.out.println("  [стойка] " + unit.getTitle()
                    + ": бронирование не поддерживается — игра только на месте");
        }
    }

    public int chargeFor(int minutes) {
        return unit.chargeFor(minutes); // правило оплаты — объект поведения из ЛР5
    }

    public String card() {
        return unit.describe(); // виртуальный вызов: настоящее описание типа
    }

    public T unit() {
        return unit;
    }

    // Обобщённый МЕТОД: свой параметр U помимо параметра класса T.
    // U тоже ограничен: только единицы оборудования.
    public <U extends BaseEquipment> boolean rateIsLowerThan(U other) {
        return unit.hourlyRate() < other.hourlyRate();
    }
}
