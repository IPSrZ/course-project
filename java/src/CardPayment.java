// Вариант оплаты «картой»: маска карты. Сумму списывает платёжный терминал —
// вторичный актёр, к которому система обращается сама.
public record CardPayment(String cardMask) implements Payment {
}
