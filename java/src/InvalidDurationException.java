// Правило нарушено: отрицательная длительность сеанса — в правильной
// программе такого быть не должно. В C++-части это ветка std::logic_error,
// в Java обе ветки — непроверяемые RuntimeException.
public class InvalidDurationException extends ClubException {
    public InvalidDurationException(int minutes) {
        super("недопустимая длительность: " + minutes + " мин (правило 5: длительность должна быть > 0)");
    }
}
