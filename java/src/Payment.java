// LR7: аналог std::variant — sealed-интерфейс: компилятор ЗНАЕТ полный
// список наследников (permits), обработчик switch обязан покрыть все
// варианты, else-ветка не нужна.
public sealed interface Payment permits CashPayment, CardPayment, DebtPayment {
}
