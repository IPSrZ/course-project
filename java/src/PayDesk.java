// LR7: обработка всех вариантов оплаты — switch с pattern matching по типу.
// Аналог std::visit из C++: для каждого варианта своя ветка, компилятор
// требует покрыть ВСЕ наследники sealed-интерфейса (default не нужен).
public final class PayDesk {
    private PayDesk() {
    }

    public static Money process(Payment payment) {
        return switch (payment) {
            case CashPayment cash -> {
                System.out.println("  [оплата] наличные: " + cash.cash());
                yield cash.cash();
            }
            case CardPayment card -> {
                System.out.println("  [оплата] карта " + card.cardMask() + ": " + card.charged());
                yield card.charged();
            }
            case DebtPayment debt -> {
                System.out.println("  [оплата] списание долга клиента " + debt.visitor()
                        + ": " + debt.writtenOff());
                yield debt.writtenOff();
            }
        };
    }
}
