#pragma once

#include <string>

namespace cyberclub {

// Ремонтный журнал — аналог Java-журнала IssueLog с AutoCloseable.
// RAII: ресурс (открытый журнал) захватывается в конструкторе и
// ОСВОБОЖДАЕТСЯ В ДЕСТРУКТОРЕ — даже при исключении (свёртка стека).
// Копирование запрещено: журнал единственный владелец записи.
class RepairJournal final {
public:
    explicit RepairJournal(std::string title);
    ~RepairJournal();

    RepairJournal(const RepairJournal&) = delete;
    RepairJournal& operator=(const RepairJournal&) = delete;

    void Write(const std::string& line);

private:
    std::string m_title;
    bool m_closed{ false };
};

}  // namespace cyberclub
