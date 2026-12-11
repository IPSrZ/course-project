// Правило нарушено: единица уже забронирована другим гостем.
public class AlreadyBookedException extends ClubException {
    public AlreadyBookedException(String title, String holder) {
        super("уже забронировано «" + title + "» (держит: " + holder + ")");
    }
}
