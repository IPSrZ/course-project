import java.util.Objects;

// LR6: денежная сумма — класс, для которого «арифметика» имеет смысл.
// В Java НЕТ перегрузки операторов: вместо operator+ — метод plus(),
// вместо operator* — метод times(). Название метода читается как действие.
public final class Money implements Comparable<Money> {
    // Поля БЕЗ модификатора: доступ в пределах пакета. Это ближайший аналог
    // friend из C++: другой класс ПАКЕТА (MoneyMath) читает их напрямую.
    // Если бы класс лежал в другом пакете, доступа уже не было бы.
    int rubles;
    int kopecks;

    public Money(int rubles, int kopecks) {
        this.rubles = rubles;
        this.kopecks = kopecks;
        normalize(); // 2 руб 150 коп -> 3 руб 50 коп; каноничная форма упрощает сравнение
    }

    // Фабрика: целое число рублей
    public static Money ofRubles(int rubles) {
        return new Money(rubles, 0);
    }

    // Вместо operator+ : возвращает НОВУЮ сумму, объекты не меняются
    public Money plus(Money other) {
        return new Money(rubles + other.rubles, kopecks + other.kopecks);
    }

    // Вместо operator* : умножение суммы на множитель
    public Money times(int factor) {
        return new Money(rubles * factor, kopecks * factor);
    }

    // Курсовой проект: вычитание выражается как plus(negate()) — минус-оператора
    // в Java нет, обратная сумма нужна кассе (сдача) и списанию с баланса.
    public Money negate() {
        return new Money(-rubles, -kopecks);
    }

    // Сравнение по содержимому (ЛР4): равны суммы одинаковой величины
    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true; // this: сравнение с самим собой — самый быстрый выход
        }
        if (!(o instanceof Money other)) {
            return false;
        }
        return totalKopecks() == other.totalKopecks();
    }

    // Равные объекты обязаны иметь одинаковый хеш
    @Override
    public int hashCode() {
        return Objects.hash(totalKopecks());
    }

    // LR5: compareTo — <0 «раньше», 0 «равны», >0 «позже»
    @Override
    public int compareTo(Money other) {
        return Integer.compare(totalKopecks(), other.totalKopecks());
    }

    @Override
    public String toString() {
        String sign = totalKopecks() < 0 ? "-" : "";
        int kop = Math.abs(kopecks);
        return sign + Math.abs(rubles) + " руб " + (kop < 10 ? "0" : "") + kop + " коп";
    }

    // Пакетный доступ (без модификатора): видна MoneyMath из того же пакета
    int totalKopecks() {
        return rubles * 100 + kopecks;
    }

    private void normalize() {
        int total = rubles * 100 + kopecks;
        rubles = total / 100;
        kopecks = total % 100;
        if (kopecks < 0) { // целочисленное деление округляет к нулю:
            kopecks += 100; // -50 коп правильно превращаются в -1 руб +50 коп
            rubles -= 1;
        }
    }
}
