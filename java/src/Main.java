import java.util.HashSet;
import java.util.Set;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== 1. Иерархия: абстрактный класс и наследники ===");
        // new BaseEquipment(...) не скомпилируется: класс абстрактный (есть abstract-метод)
        BaseEquipment[] fund = {
            new GamingPC("PC-01", new Zone("A-1"), "RTX-4060", 16),
            new GameConsole("Console-01", new Zone("A-1"), "PlayStation 5", 2, "PS5-2024-A1"),
            new GameConsole("Console-02", new Zone("A-2"), "Xbox Series X", 4, "XSX-2024-B7"),
        };
        for (BaseEquipment item : fund) { // полиморфизм: один интерфейс для всех наследников
            System.out.println("  инв#" + item.getInventoryNumber() + ": " + item.describe());
            item.reportToZone();
        }

        System.out.println("\n=== 2. protected: header() доступен только наследникам ===");
        System.out.println("  " + fund[0].describe()); // собрано через protected header()
        System.out.println("  -- снаружи header() не вызвать: это деталь иерархии --");

        System.out.println("\n=== 3. @Override: дополняет базу (GamingPC) и заменяет (GameConsole) ===");
        System.out.println("  PC:     " + fund[0].describe());
        System.out.println("  консоль: " + fund[1].describe());
        System.out.println("  -- GameConsole описан без super.describe(), GamingPC - через него --");

        System.out.println("\n=== 4. Поверхностная копия: две единицы делят одну зону ===");
        Zone sharedZone = new Zone("C-1");
        GamingPC first = new GamingPC("PC-10", sharedZone, "RTX-4060", 16);
        GamingPC second = new GamingPC("PC-11", sharedZone, "RTX-4070 Ti", 16);
        second.renameZone("C-9"); // меняется ЕДИНАЯ зона
        System.out.println("  first видит:  " + first.describe());
        System.out.println("  second видит: " + second.describe());
        System.out.println("  -- изменение копии затронуло оригинал: поверхностная семантика --");

        System.out.println("\n=== 5. Глубокая копия: конструктор копирования ===");
        GamingPC original = new GamingPC("PC-20", new Zone("D-1"), "RTX-4060", 16);
        GamingPC copy = new GamingPC(original); // у копии СВОЯ зона
        copy.renameZone("D-7");
        System.out.println("  original: " + original.describe());
        System.out.println("  copy:     " + copy.describe());
        System.out.println("  -- оригинал остался в зоне D-1: копия независима --");

        System.out.println("\n=== 6. this: передача себя, self-проверка в equals ===");
        original.reportToZone(); // reportToZone передаёт this в zone.report(...)
        System.out.println("  -- выше: [зона D-1] получила отчёт - объект передал сам себя --");

        System.out.println("\n=== 7. Статические члены: счётчик на весь класс ===");
        System.out.println("  следующий номер: " + BaseEquipment.nextInventoryNumber());
        System.out.println("  и следующий:     " + BaseEquipment.nextInventoryNumber());
        GamingPC pc = new GamingPC("PC-30", new Zone("E-1"), "RTX-4090", 24);
        System.out.println("  создан инв#" + pc.getInventoryNumber() + " (счётчик продолжил счёт)");

        System.out.println("\n=== 8. Строки: конкатенация, поиск, подстрока, сравнение ===");
        String serial = BaseEquipment.normalizeSerial("RX-6600-XT");
        System.out.println("  нормализованный серийник: " + serial);
        String gpu = "GeForce RTX-4060 OC";
        int pos = gpu.indexOf("RTX");
        if (pos >= 0) {
            System.out.println("  позиция модели: " + pos + ", подстрока: " + gpu.substring(pos, pos + 8));
        }
        if (gpu.equals("GeForce RTX-4060 OC")) {
            System.out.println("  сравнение: точное совпадение");
        }
        System.out.println("  метка: " + "PC-01 @ ".concat(gpu));

        System.out.println("\n=== 9. equals и hashCode: равенство по серийному номеру ===");
        GameConsole a = new GameConsole("Console-10", null, "Switch 2", 2, "NS2-7777-X");
        GameConsole b = new GameConsole("Console-11", null, "Switch 2", 2, "NS2-7777-X");
        GameConsole c = new GameConsole("Console-12", null, "Switch 2", 2, "NS2-9999-Y");
        System.out.println("  a.equals(b): " + a.equals(b) + " (одинаковый серийник)");
        System.out.println("  a.equals(c): " + a.equals(c) + " (разные серийники)");
        System.out.println("  hashCode a/b/c: " + a.hashCode() + " / " + b.hashCode() + " / " + c.hashCode());
        Set<GameConsole> stock = new HashSet<>();
        stock.add(a);
        stock.add(b); // равна a -> не добавится
        stock.add(c);
        System.out.println("  в HashSet лежит: " + stock.size() + " (равные объекты не дублируются)");

        System.out.println("\n=== 10. final: GameConsole объявлен final ===");
        System.out.println("  -- class Hacker extends GameConsole не скомпилируется: final запрещает --");

        System.out.println("\n=== done ===");
    }
}
