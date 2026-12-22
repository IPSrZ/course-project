#pragma once

#include "money.hpp"

#include <string>
#include <variant>

namespace cyberclub {

class Client;

// Способ оплаты — «сумма типов» (ЛР7): в каждый момент оплата ровно
// одна из трёх альтернатив. C++: std::variant (Java: sealed-интерфейс).
struct CashPayment {
    Money handed;  // сколько сдано наличными на кассе (сдачу считает касса)
};

struct CardPayment {
    std::string cardMask;  // "4276 **** **** 0042" — платёжный терминал
};

struct DebtPayment {
    // Оплата с депозита клиента: не хватило — долг (сеанс не оплачен).
};

using Payment = std::variant<CashPayment, CardPayment, DebtPayment>;

// Касса: обрабатывает способ оплаты через std::visit с обобщённой лямбдой
// (компилятор требует покрыть ВСЕ альтернативы) и возвращает сумму,
// вошедшую в выручку клуба.
[[nodiscard]] Money ChargePayment(const Payment& payment, const Money& amount,
                                  Client& client);

}  // namespace cyberclub
