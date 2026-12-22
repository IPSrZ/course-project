#pragma once

#include "money.hpp"

#include <string>

namespace cyberclub {

// Клиент — сущность картотеки (диаграмма классов: имя, баланс = 0).
// Баланс — депозит клиента в клубе. Ограничение «{баланс не может стать
// отрицательным}» живёт в Withdraw(): при нехватке возвращается false —
// так фиксируется долг (UC-3, расширение 4a).
class Client final {
public:
    explicit Client(std::string name);

    // ВнестиОплату(сумма): клиент пополняет депозит.
    void Deposit(const Money& amount);

    // Списать(сумма): удержание за сеанс или за повреждение.
    [[nodiscard]] bool Withdraw(const Money& amount);

    [[nodiscard]] const std::string& Name() const;
    [[nodiscard]] const Money& Balance() const;

private:
    std::string m_name;
    Money m_balance;
};

[[nodiscard]] std::string ToString(const Client& client);

}  // namespace cyberclub
