public abstract class BaseEquipment implements Comparable<BaseEquipment> {
    private static int lastNumber = 0; // статическое поле: одно на весь клуб

    private final int inventoryNumber;
    private String title;
    private Zone zone;
    private PricingPolicy pricing = new PerMinuteBilling(); // LR5: правило оплаты создаётся вместе с объектом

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

    // LR5: final-метод — переопределить его нельзя (компилятор запретит), поэтому
    // версия ВСЕГДА базовая, даже у наследника. Это раннее связывание: в Java
    // раннее связывание получают static-, private- и final-методы.
    public final String category() {
        return "единица оборудования";
    }

    // LR5: static-методы тоже связываются рано — по типу выражения при компиляции.
    // Наследники СКРЫВАЮТ этот метод своей версией (hiding, а не переопределение).
    public static String kind() {
        return "единица оборудования (static)";
    }

    // LR5: сравнение по названию, при равенстве — по инвентарному номеру.
    // compareTo < 0, если этот объект раньше; 0 — равны; > 0 — позже.
    // Arrays.sort знает только о Comparable — сортировка заработала «бесплатно».
    @Override
    public int compareTo(BaseEquipment other) {
        int byTitle = getTitle().compareTo(other.getTitle());
        return byTitle != 0 ? byTitle : Integer.compare(inventoryNumber, other.inventoryNumber);
    }

    // --- LR5: конфигурирование — правило оплаты сеанса --------------------

    // Статическое конфигурирование: политика создана в поле при рождении объекта.
    // Динамическое: подмена политики в любой момент — поведение меняется.
    public void setPricing(PricingPolicy policy) {
        this.pricing = policy;
    }

    public String pricingName() {
        return pricing.name();
    }

    public int chargeFor(int minutes) {
        if (minutes < 0) {
            throw new InvalidDurationException(minutes); // правило -> исключение
        }
        return pricing.sessionCost(hourlyRate(), minutes); // виртуальный тариф + политика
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
