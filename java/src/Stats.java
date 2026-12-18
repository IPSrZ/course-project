import java.util.List;

// LR6: обобщённый метод с ограничением типа <T extends Number> — аналог
// концепта в C++. Ограничение гарантирует: у любого T есть doubleValue(),
// intValue() и другие методы Number. С неподходящим типом (например,
// List<String>) метод просто не скомпилируется.
public final class Stats {
    private Stats() {
    }

    public static <T extends Number> double average(List<T> values) {
        if (values.isEmpty()) {
            return 0;
        }
        double sum = 0;
        for (T value : values) {
            sum += value.doubleValue(); // разрешено ограничением T extends Number
        }
        return sum / values.size();
    }
}
