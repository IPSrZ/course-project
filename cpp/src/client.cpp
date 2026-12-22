#include "client.hpp"

#include "club_error.hpp"

#include <sstream>
#include <utility>

namespace cyberclub {

Client::Client(std::string name)
    : m_name{ std::move(name) } {
    const auto first = m_name.find_first_not_of(" \t");
    if (first == std::string::npos) {
        throw ClubError{ "имя клиента не может быть пустым" };
    }
    m_name = m_name.substr(0, m_name.find_last_not_of(" \t") + 1);
}

void Client::Deposit(const Money& amount) {
    if (amount < Money{ 0, 0 }) {
        throw ClubError{ "взнос не может быть отрицательным" };
    }
    m_balance += amount;
}

bool Client::Withdraw(const Money& amount) {
    if (amount <= Money{ 0, 0 }) {
        throw ClubError{ "сумма списания должна быть положительной" };
    }
    if (m_balance < amount) {
        return false;  // {баланс не может стать отрицательным}
    }
    m_balance += amount.Negate();
    return true;
}

const std::string& Client::Name() const {
    return m_name;
}

const Money& Client::Balance() const {
    return m_balance;
}

std::string ToString(const Client& client) {
    std::ostringstream os;
    os << client.Name() << " (баланс: " << client.Balance() << ")";
    return os.str();
}

}  // namespace cyberclub
