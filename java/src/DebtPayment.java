// Вариант оплаты «списанием долга»: у постоянного клиента есть депозит клуба.
public record DebtPayment(String visitor, Money writtenOff) implements Payment {
}
