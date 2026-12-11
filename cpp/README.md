# Lab 05 — C++ polymorphism: interfaces, configuration, exceptions

Продолжение иерархии ЛР 4: абстрактный `BaseEquipment` (маска `Base*`),
наследники `GamingPC`, `GameConsole` (`final`) и новый `ArcadeMachine`.

Ключевые точки:
- интерфейс `IBookable` (маска `I*`): только чисто виртуальные методы и
  виртуальный деструктор, полей нет — контракт «можно забронировать заранее»;
- интерфейс реализуют два класса (`GamingPC`, `GameConsole`), функция
  `ServeBooking(IBookable&)` работает через контракт и не знает конкретных классов;
- множественное наследование: `class GamingPC : public BaseEquipment, public IBookable`;
- раннее связывание: невиртуальный `Category()` выбирается при компиляции
  по типу указателя/переменной (наследники его скрывают, а не переопределяют);
  позднее: виртуальный `Describe()` — по настоящему типу объекта;
- `dynamic_cast<IBookable*>(&unit)` — проверка «умеет ли объект бронироваться»
  на границе: `ArcadeMachine` интерфейс не реализует и получает отказ;
  длинная цепочка таких проверок по конкретным типам — признак того, что
  различие в поведении должно быть виртуальным методом;
- конфигурирование: объект поведения `IPricingPolicy` — правило расчёта
  стоимости сеанса (`PerMinuteBilling`, `HourlyRoundedBilling`,
  `FixedRateBilling`), хранится в `std::unique_ptr<IPricingPolicy>`;
  создаётся вместе с единицей (статическое конфигурирование) и заменяется
  во время работы `SetPricing` (динамическое);
- исключения: `ClubError : std::runtime_error` → `AlreadyBookedError`,
  `NotBookedError`; `InvalidDurationError : std::logic_error` (отрицательная
  длительность); обработчики `catch` идут от частного типа к общему,
  перехват по `const&`; в демо видно и успешное действие, и перехваченное
  нарушение; свёртка стека показана на объекте, уничтоженном при вылёте
  исключения;
- деструкторы и перемещающие операции помечены `noexcept` (правило пяти
  из ЛР 4 сохранено).

## Сборка и запуск

```bash
g++ -std=c++17 -Wall -Wextra -I include \
  src/main.cpp src/zone.cpp src/base_equipment.cpp src/gaming_pc.cpp \
  src/game_console.cpp src/arcade_machine.cpp src/pricing.cpp \
  -o app
./app
```

Эталонный вывод программы — `console_output.txt` в корне репозитория.
