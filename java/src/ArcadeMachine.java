// LR5: аркадный автомат — единица оборудования киберклуба, которую НЕЛЬЗЯ
// забронировать заранее: играют только на месте. Нарочно НЕ реализует Bookable —
// на нём видна проверка instanceof.
public class ArcadeMachine extends BaseEquipment {
    private int gamesCount;

    public ArcadeMachine(String title, Zone zone, int gamesCount) {
        super(title, zone);
        this.gamesCount = gamesCount;
        System.out.println("[ctor] ArcadeMachine: " + title + " (" + gamesCount + " игр)");
    }

    @Override
    public int hourlyRate() {
        return 80;
    }

    @Override
    public String describe() {
        return "Аркадный автомат «" + getTitle() + "», " + gamesCount + " игр, тариф "
                + hourlyRate() + " руб/час";
    }

    public static String kind() {
        return "аркадный автомат (static)"; // скрывает BaseEquipment.kind()
    }

    public int gamesCount() {
        return gamesCount;
    }
}
