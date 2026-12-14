public abstract class BaseEquipment {
    private static int lastNumber = 0; // статическое поле: одно на весь клуб

    private final int inventoryNumber;
    private String title;
    private Zone zone;

    // protected: создавать базовый класс напрямую нельзя, только наследникам
    protected BaseEquipment() {
        this.inventoryNumber = nextInventoryNumber();
        this.title = "без названия";
        System.out.println("[ctor] BaseEquipment по умолчанию: инв#" + inventoryNumber);
    }

    protected BaseEquipment(String title, Zone zone) {
        this.inventoryNumber = nextInventoryNumber();
        this.title = title;
        this.zone = zone;
        System.out.println("[ctor] BaseEquipment: инв#" + inventoryNumber + " " + title);
    }

    // Конструктор копирования: глубокая копия — у копии своя зона
    protected BaseEquipment(BaseEquipment other) {
        this.inventoryNumber = nextInventoryNumber();
        this.title = other.title;
        this.zone = (other.zone != null) ? new Zone(other.zone.code()) : null;
        System.out.println("[ctor] BaseEquipment (копия): инв#" + inventoryNumber + " " + title);
    }

    // Статический метод: вызывается без объекта, работает только со статикой
    public static int nextInventoryNumber() {
        return ++lastNumber;
    }

    // Обработка строк: привести серийный номер к единому виду, убрав дефисы
    public static String normalizeSerial(String serial) {
        StringBuilder result = new StringBuilder();
        for (char symbol : serial.toCharArray()) {
            if (symbol != '-') {
                result.append(symbol);
            }
        }
        return result.toString();
    }

    // Абстрактный метод: у каждого типа оборудования свой тариф
    public abstract int hourlyRate();

    // Готовая реализация: наследники дополняют через super.describe() или заменяют
    public String describe() {
        return header() + ", тариф " + hourlyRate() + " руб/час";
    }

    public String getTitle() {
        return title;
    }

    public int getInventoryNumber() {
        return inventoryNumber;
    }

    public void renameZone(String code) {
        if (zone != null) {
            zone.renameCode(code);
        }
    }

    public void reportToZone() {
        if (zone != null) {
            zone.report(this); // this: передача текущего объекта другому объекту
        }
    }

    // protected: нужна наследникам для сборки описания, остальному коду не нужна
    protected String header() {
        return title + " [зона " + (zone != null ? zone.code() : "-") + "]";
    }
}
