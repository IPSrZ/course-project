# Lab 06 — C++ static polymorphism: overloading, operators, friend, templates

Продолжение ЛР 5 (та же иерархия `BaseEquipment` → `GamingPC` /
`GameConsole` (`final`) / `ArcadeMachine`, интерфейсы `IBookable` и
`IPricingPolicy`). Стандарт **C++20**: перегрузка функций и операторов,
дружественные функции, шаблоны с концептами — версия кода выбирается
компилятором (статический полиморфизм), а не во время работы.

Ключевые точки:
- **перегрузка методов** (не конструкторов!): `Club::Find(std::string_view)`
  и `Club::Find(int)` — поиск по названию и по инвентарному номеру;
  версию выбирает компилятор по типу аргумента;
- **перегрузка операторов** — класс `Money` (рубли + копейки):
  `operator==` и `operator<=>` defaulted (каноничная форма копеек 0..99),
  из `<=>` бесплатно порождаются `<, <=, >, >=`; арифметика `+`/`+=`,
  `*`/`*=` — составные версии члены класса, свободные `+`/`*` написаны
  через них;
- **дружественная функция**: `operator<<(ostream&, const Money&)` —
  не член (слева поток), поэтому класс объявляет его `friend` и даёт доступ
  к закрытым полям;
- **operator<< для иерархии**: свободная функция
  `operator<<(ostream&, const BaseEquipment&)` вызывает публичный
  ВИРТУАЛЬНЫЙ `Describe()` — через ссылку на абстрактный класс печатается
  описание НАСТОЯЩЕГО типа; friend ему не нужен;
- **шаблонная функция с концептом**: `TotalCharge<T>` + концепт `Priced`
  (требует `const ChargeFor(int) -> int`); вызов с `int`/`Club` не
  компилируется — концепт проверяется компилятором (закомментированные
  вызовы в `main.cpp`), а не через `static_assert`;
- **шаблонный класс**: `BookingDesk<T>` с ограничением
  `concept EquipmentUnit = std::derived_from<T, BaseEquipment>` — типы
  из иерархии ЛР 4; нешаблонные методы `TryBook` (решение через
  `if constexpr (BookableUnit<T>)` — проверка бронируется ли тип,
  разрешается при компиляции, в contrast с `dynamic_cast` из ЛР 5),
  `ChargeFor`, `Card`; **шаблонный метод**
  `RateIsLowerThan<U>` со своим параметром шаблона; используется
  с `GamingPC`, `GameConsole` и `ArcadeMachine`;
- шаблоны (`total_charge.hpp`, `booking_desk.hpp`) целиком лежат в
  заголовочных файлах; `new`/`delete` нет нигде.

## Сборка и запуск

```bash
g++ -std=c++20 -Wall -Wextra -I include \
  src/main.cpp src/money.cpp src/club.cpp src/zone.cpp \
  src/base_equipment.cpp src/gaming_pc.cpp src/game_console.cpp \
  src/arcade_machine.cpp src/pricing.cpp \
  -o app
./app
```

Эталонный вывод программы — `console_output.txt` в корне репозитория.
