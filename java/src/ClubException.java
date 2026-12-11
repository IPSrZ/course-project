// LR5: собственное исключение предметной области. Наследник RuntimeException —
// непроверяемое (unchecked): компилятор не требует ни перехватить его, ни
// объявить в throws. Базовое для всех нарушений правил киберклуба.
public class ClubException extends RuntimeException {
    public ClubException(String message) {
        super(message);
    }
}
