public final class GameConsole extends BaseEquipment implements Bookable {
    // final у класса: от приставки не наследуются, иерархия заканчивается здесь
    private final String serial;
    private String platform;
    private int controllers;
    private String bookedBy = ""; // состояние брони: пусто = брони нет

    public GameConsole(String title, Zone zone, String platform, int controllers, String serial) {
        super(title, zone);
        this.platform = platform;
        this.controllers = controllers;
        this.serial = serial;
        System.out.println("[ctor] GameConsole: " + title + " (" + platform + ", серийник " + serial
                + ")");
    }

    // Конструктор копирования (глубокая копия базы + свои поля)
    public GameConsole(GameConsole other) {
        super(other);
        this.platform = other.platform;
        this.controllers = other.controllers;
        this.serial = other.serial;
        System.out.println("[ctor] GameConsole (копия): " + platform);
    }

    @Override
    public int hourlyRate() {
        return 100;
    }

    public static String kind() {
        return "приставка (static)"; // скрывает BaseEquipment.kind()
    }

    // --- LR5: контракт Bookable --------------------------------------------

    @Override
    public void bookFor(String visitor) {
        if (!bookedBy.isEmpty()) {
            throw new AlreadyBookedException(getTitle(), bookedBy); // правило -> исключение
        }
        bookedBy = visitor;
        System.out.println("  [бронь] " + getTitle() + " забронирована для " + visitor);
    }

    @Override
    public void cancelBooking() {
        if (bookedBy.isEmpty()) {
            throw new NotBookedException(getTitle()); // правило -> исключение
        }
        System.out.println("  [бронь] бронь на " + getTitle() + " снята (была: " + bookedBy + ")");
        bookedBy = "";
    }

    @Override
    public boolean isBooked() {
        return !bookedBy.isEmpty();
    }

    @Override
    public String describe() {
        // заменяет метод базового класса полностью, без super.describe()
        return "Приставка «" + getTitle() + "» на " + platform + ", геймпадов " + controllers
                + ", тариф " + hourlyRate() + " руб/час";
    }

    // Сравнение по содержимому: приставки равны, если совпадает серийный номер
    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true; // this: проверка на сравнение с самим собой
        }
        if (!(o instanceof GameConsole other)) {
            return false;
        }
        return serial.equals(other.serial);
    }

    // Равные объекты обязаны иметь одинаковый хеш
    @Override
    public int hashCode() {
        return serial.hashCode();
    }

    public String platform() {
        return platform;
    }

    public int controllers() {
        return controllers;
    }

    public String serial() {
        return serial;
    }
}
