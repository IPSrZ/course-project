// Правило нарушено: подтверждать приход не по чему — брони с таким номером нет.
public class NotBookedException extends ClubException {
    public NotBookedException(int bookingId) {
        super("брони нет: №" + bookingId + " — подтверждать нечего");
    }
}
