// LR6: ближайший аналог дружественной функции из C++. MoneyMath — НЕ метод
// класса Money, но читает его поля напрямую: поля Money объявлены БЕЗ
// модификатора (пакетный доступ).
//
// Отличие от friend: в C++ класс сам перечисляет, КАКИМ конкретно функциям
// разрешён доступ к закрытым членам (доступ точечный); пакетный доступ в
// Java шире — его получает ЛЮБОЙ класс того же пакета, отдельным классам
// доступ выдать нельзя, а запретить соседу по пакету — тоже нельзя.
public final class MoneyMath {
    private MoneyMath() {
    }

    // «Дружественная» функция: складывает две суммы, читая чужие поля
    public static Money plus(Money a, Money b) {
        return new Money(a.rubles + b.rubles, a.kopecks + b.kopecks); // поля без private!
    }

    // Сумма N визитов: базовая стоимость + сбор, умноженные на число визитов
    public static Money receipt(Money base, Money fee, int visits) {
        return plus(base, fee).times(visits);
    }
}
