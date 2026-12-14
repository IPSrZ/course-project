public class GamingPC extends BaseEquipment {
    private String gpu;
    private int ramGb;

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
