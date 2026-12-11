// Правило нарушено: снимать нечего — брони нет.
public class NotBookedException extends ClubException {
    public NotBookedException(String title) {
        super("брони нет: «" + title + "» — снимать нечего");
    }
}
