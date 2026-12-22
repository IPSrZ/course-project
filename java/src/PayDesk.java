// Касса: обрабатывает способ оплаты. Payment — sealed-интерфейс (аналог
// std::variant из ЛР7): компилятор знает ПОЛНЫЙ список вариантов, поэтому
// switch с pattern matching обязан покрыть их все — else-ветка не нужна.
public final class PayDesk {
    private PayDesk() {
    }

    // Возвращает сумму, вошедшую в выручку клуба
    public static Money charge(Payment payment, Money amount, Client client) {
        return switch (payment) {
            case CashPayment cash -> {
                if (cash.handed().compareTo(amount) < 0) {
                    throw new ClubException("наличных не хватает: сдано " + cash.handed()
                            + ", к оплате " + amount);
                }
                Money change = cash.handed().plus(amount.negate()); // сдача
                System.out.println("  [касса] наличные: сдано " + cash.handed() + ", сдача " + change);
                yield amount;
            }
            case CardPayment card -> {
                System.out.println("  [платёжный терминал] карта " + card.cardMask()
                        + ": списано " + amount);
                yield amount;
            }
            case DebtPayment debt -> {
                if (!client.withdraw(amount)) {
                    throw new ClubException("на депозите «" + client.name() + "» нет " + amount
                            + " — оплата не принята");
                }
                System.out.println("  [касса] оплата с депозита " + client.name() + ": " + amount);
                yield amount;
            }
        };
    }
}
