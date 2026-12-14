public class Zone {
    private String code;

    public Zone(String code) {
        this.code = code; // this различает поле и параметр
        System.out.println("[ctor] Зона создана: " + code);
    }

    // Конструктор копирования: глубокая копия получает свою зону
    public Zone(Zone other) {
        this.code = other.code;
        System.out.println("[ctor] Копия зоны: " + code);
    }

    public void renameCode(String code) {
        System.out.println("  [зона] " + this.code + " переименована в " + code);
        this.code = code;
    }

    // Принимает другой объект: единица сообщает себя зоне через this
    public void report(BaseEquipment item) {
        System.out.println("  [зона " + code + "] получила отчёт: " + item.describe());
    }

    public String code() {
        return code;
    }
}
