// Вариант оплаты «картой»: маска карты + списанная сумма.
public record CardPayment(String cardMask, Money charged) implements Payment {
}
