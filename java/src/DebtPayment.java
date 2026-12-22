// Вариант оплаты «с депозита»: у клиента есть баланс в клубе.
// Не хватило — касса бросит ClubException, сеанс останется неоплаченным (долг).
public record DebtPayment() implements Payment {
}
