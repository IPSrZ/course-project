#include "journal.hpp"

#include <iostream>
#include <utility>

namespace cyberclub {

// RAII: захват ресурса «открытый журнал» — в конструкторе, освобождение —
// в деструкторе. Даже если между созданием и концом блока вылетит
// исключение, деструктор вызовется при свёртке стека и журнал закроется.
RepairJournal::RepairJournal(std::string title)
    : m_title{ std::move(title) } {
    std::cout << "[+] журнал открыт: " << m_title << '\n';
}

RepairJournal::~RepairJournal() {
    if (m_closed) {
        return;
    }
    m_closed = true;
    std::cout << "[-] журнал закрыт: " << m_title << '\n';
}

void RepairJournal::Write(const std::string& line) {
    if (m_closed) {
        return;
    }
    std::cout << "    " << line << '\n';
}

}  // namespace cyberclub
