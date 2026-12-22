// Правило 3 нарушено: на это место уже есть бронь, интервалы пересекаются.
public class AlreadyBookedException extends ClubException {
    public AlreadyBookedException(Place place, String details) {
        super("место №" + place.number() + ": бронь невозможна — " + details);
    }
}
