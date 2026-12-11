# Lab 05 — Java polymorphism: interfaces, configuration, exceptions

Та же иерархия, что в C++-части (ветка `lab-05-cpp`): абстрактный
`BaseEquipment`, наследники `GamingPC`, `GameConsole` (`final`) и новый
`ArcadeMachine`.

Ключевые точки:
- интерфейс `Bookable` — в Java БЕЗ префикса I (соглашение языка):
  контракт «можно забронировать заранее»; реализуют `GamingPC` и
  `GameConsole`, метод `serveBooking(Bookable)` работает через контракт
  и не знает конкретных классов;
- множественное наследование: `class GamingPC extends BaseEquipment
  implements Bookable` — один родитель + сколько угодно интерфейсов;
  `ArcadeMachine` наследует только `BaseEquipment`;
- раннее связывание в Java: static-, private- и final-методы. В демо:
  final-метод `category()` (версия всегда базовая) и static-метод `kind()`
  (наследники скрывают; вызов `item.kind()` связывается по типу ССЫЛКИ,
  не объекта); позднее — обычный `describe()`: в Java все методы виртуальны;
- проверка типа: `item instanceof Bookable bookable` — автомат в бронировании
  отказан; цепочка if/else по конкретным типам — признак, что поведение
  должно жить в виртуальном методе;
- стандартный интерфейс `Comparable<BaseEquipment>`: сортировка по названию
  через `Arrays.sort` (сортировка знает только о Comparable);
- конфигурирование: объект поведения `PricingPolicy` (PerMinute / HourlyRounded /
  FixedRate), поле типа интерфейса; создаётся вместе с объектом (статическое)
  и подменяется `setPricing` во время работы (динамическое);
- исключения: `ClubException extends RuntimeException` →
  `AlreadyBookedException`, `NotBookedException`, `InvalidDurationException`;
  catch от частного к общему; `finally` выполняется и после успеха, и после
  исключения (в C++ finally нет — там деструктор/RAII).

## Сборка и запуск

```bash
javac -encoding UTF-8 -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

Эталонный вывод программы — `console_output_java.txt` в корне репозитория.
