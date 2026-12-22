// Вариант оплаты «наличными»: сколько сдано на кассе (сдачу считает касса).
public record CashPayment(Money handed) implements Payment {
}
