#include "payment.hpp"

#include "client.hpp"
#include "club_error.hpp"

#include <iostream>
#include <type_traits>
#include <utility>

namespace cyberclub {

// ЛР7: обработка суммы типов — std::visit с обобщённой лямбдой (auto).
// Аналог switch по sealed-интерфейсу в Java: компилятор требует покрыть
// ВСЕ альтернативы variant, ветка «по умолчанию» не нужна.
Money ChargePayment(const Payment& payment, const Money& amount, Client& client) {
    return std::visit([&amount, &client](const auto& alternative) -> Money {
        using Alt = std::decay_t<decltype(alternative)>;
        if constexpr (std::is_same_v<Alt, CashPayment>) {
            if (alternative.handed < amount) {
                throw ClubError{ "наличных не хватает: сдано " + ToString(alternative.handed)
                                 + ", к оплате " + ToString(amount) };
            }
            const Money change = alternative.handed + amount.Negate();  // сдача
            std::cout << "  [касса] наличные: сдано " << alternative.handed
                      << ", сдача " << change << '\n';
            return amount;
        } else if constexpr (std::is_same_v<Alt, CardPayment>) {
            // Платёжный терминал — вторичный актёр: система обращается к нему сама.
            std::cout << "  [платёжный терминал] карта " << alternative.cardMask
                      << ": списано " << amount << '\n';
            return amount;
        } else {  // DebtPayment — последняя оставшаяся альтернатива
            if (!client.Withdraw(amount)) {
                throw ClubError{ "на депозите «" + client.Name() + "» нет "
                                 + ToString(amount) + " — оплата не принята" };
            }
            std::cout << "  [касса] оплата с депозита " << client.Name() << ": " << amount << '\n';
            return amount;
        }
    }, payment);
}

}  // namespace cyberclub
