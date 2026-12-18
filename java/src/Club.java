import java.util.ArrayList;

// Фонд клуба: список хранит ТИП BaseEquipment, лежат в нём наследники
// (полиморфная коллекция из ЛР4/ЛР5).
public final class Club {
    private final ArrayList<BaseEquipment> fund = new ArrayList<>();

    public void add(BaseEquipment unit) {
        fund.add(unit);
    }

    // LR6: перегрузка методов — одно ИМЯ, разные ПАРАМЕТРЫ. Какую версию
    // вызвать, компилятор решает по типу аргумента ещё при компиляции:
    // club.find("PC-01") и club.find(1) — два разных метода.
    public BaseEquipment find(String title) {
        for (BaseEquipment unit : fund) {
            if (unit.getTitle().equals(title)) {
                return unit;
            }
        }
        return null; // «не нашли» — нормальный результат поиска, не ошибка
    }

    public BaseEquipment find(int inventoryNumber) {
        for (BaseEquipment unit : fund) {
            if (unit.getInventoryNumber() == inventoryNumber) {
                return unit;
            }
        }
        return null;
    }

    public int count() {
        return fund.size();
    }

    // Через ссылку на базовый класс каждый наследник печатает СВОЁ описание:
    // метод describe() виртуален (позднее связывание из ЛР5)
    public void printFund() {
        for (BaseEquipment unit : fund) {
            System.out.println("  " + unit.describe());
        }
    }
}
