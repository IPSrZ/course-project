// Вариант оплаты «наличными»: record из ЛР3 — неизменяемый носитель данных.
public record CashPayment(Money cash) implements Payment {
}
