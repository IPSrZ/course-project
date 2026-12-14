# Lab 04 — C++ inheritance

Иерархия оборудования киберклуба: абстрактный `BaseEquipment` (маска `Base*`)
и наследники `GamingPC`, `GameConsole` (`final`). Зона клуба — `Zone`.

Ключевые точки:
- чисто виртуальные методы: `HourlyRate()`, `Clone()`;
- `protected`: метод `Header()` и protected-конструкторы/копии базы;
- виртуальный деструктор + уничтожение через `std::unique_ptr<BaseEquipment>`;
- поверхностная копия — общая `Zone` через `std::shared_ptr`;
- глубокая копия — свой `Zone` (копирующий конструктор + `Clone()`);
- правило пяти в `BaseEquipment`, правило нуля (defaulted) в наследниках;
- `final` на `GameConsole`, `override` у всех переопределений;
- строки: `NormalizeSerial` (конкатенация, `find`, `substr`, сравнение);
- `this`: самоприсваивание, возврат `*this`, передача `*this` в `Zone::Report`;
- статические члены: счётчик `m_lastNumber`, `NextInventoryNumber()`.

## Сборка и запуск

```bash
g++ -std=c++17 -Wall -Wextra -I include \
  src/main.cpp src/zone.cpp src/base_equipment.cpp src/gaming_pc.cpp src/game_console.cpp \
  -o app
./app
```
