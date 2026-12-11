public class GamingPC extends BaseEquipment implements Bookable {
    private String gpu;
    private int ramGb;
    private String bookedBy = ""; // состояние брони: пусто = брони нет

    public GamingPC(String title, Zone zone, String gpu, int ramGb) {
        super(title, zone); // вызов конструктора базового класса — первой строкой
        this.gpu = gpu;
        this.ramGb = ramGb;
        System.out.println("[ctor] GamingPC: " + title + " (GPU " + gpu + ", RAM " + ramGb + " ГБ)");
    }

    // Конструктор копирования: база копируется глубоко, поля — свои
    public GamingPC(GamingPC other) {
        super(other);
        this.gpu = other.gpu;
        this.ramGb = other.ramGb;
        System.out.println("[ctor] GamingPC (копия): " + gpu);
    }

    @Override
    public int hourlyRate() {
        return 150;
    }

    public static String kind() {
        return "игровой ПК (static)"; // скрывает BaseEquipment.kind()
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
        // дополняет метод базового класса
        return super.describe() + ", GPU " + gpu + ", RAM " + ramGb + " ГБ";
    }

    public String gpu() {
        return gpu;
    }

    public int ramGb() {
        return ramGb;
    }
}
