# Lab 06 — Java static polymorphism: overloading, Money, generics

Та же иерархия, что в C++-части (ветка `lab-06-cpp`): `BaseEquipment`,
`GamingPC`, `GameConsole` (`final`), `ArcadeMachine`.

Ключевые точки:
- **перегрузка методов** — как в C++: `Club.find(String title)` и
  `Club.find(int inventoryNumber)` — одно имя, разные параметры; версию
  выбирает компилятор по типу аргумента. Перегруженные конструкторы не
  считаются — они уже были в ЛР2/ЛР4;
- **операторов в Java нет**: для денежной суммы `Money` вместо
  арифметических операторов написаны методы `plus(Money)` и `times(int)`;
  сравнение — `equals`/`compareTo` из ЛР4/ЛР5, вывод — `toString` из ЛР3.
  Перегрузка операторов в Java не введена намеренно: читаемость (неочевидный
  `+` для своих типов легко ошибочно прочитать как сложение чисел), простота
  языка и отсутствие ссылочной арифметики;
- **аналог дружественной функции** — доступ в пределах пакета: поля
  `Money.rubles`/`Money.kopecks` объявлены БЕЗ модификатора, поэтому класс
  `MoneyMath` (тот же пакет) читает их напрямую. Отличие от `friend`: в C++
  доступ выдаётся конкретной функции, в Java — всему пакету целиком;
- **обобщённый метод с ограничением**: `Stats.<T extends Number> average(List<T>)`;
- **обобщённый класс с ограничением**: `BookingDesk<T extends BaseEquipment>`
  (аналог концепта `std::derived_from`), внутри — обобщённый метод
  `<U extends BaseEquipment> rateIsLowerThan(U)` и обычные методы
  `tryBook` (instanceof Bookable), `chargeFor`, `card`.

## Сборка и запуск

```bash
javac -encoding UTF-8 -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

Эталонный вывод программы — `console_output_java.txt` в корне репозитория.
