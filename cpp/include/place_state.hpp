#pragma once

#include <string>

namespace cyberclub {

// Состояние места — перечисление с диаграммы классов задания 3:
// Свободно / Занято / Сломано / В ремонте.
// Жизненный цикл: свободно -> занято -> свободно;
// свободно|занято -> (после закрытия сеанса) сломано -> в ремонте -> свободно.
enum class PlaceState {
    Free,
    Busy,
    Broken,
    InRepair,
};

[[nodiscard]] std::string ToString(PlaceState state);

}  // namespace cyberclub
