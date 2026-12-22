// Периферия места: монитор, клавиатура, мышь, наушники. Из описания
// предметной области (задание 2): «место — это игровой компьютер вместе
// с периферией». Часть композиции «Место -> Периферия, 1 — 1..*»: создаётся
// для конкретного места и отдельно от него не существует.
public final class Hardware {
    private final String model;

    public Hardware(String model) {
        this.model = model;
    }

    public String model() {
        return model;
    }

    @Override
    public String toString() {
        return model;
    }
}
