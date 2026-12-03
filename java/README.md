# Lab 04 — Java inheritance

Та же иерархия, что в C++-части: абстрактный `BaseEquipment`, наследники
`GamingPC` и `GameConsole` (`final`), зона клуба — `Zone`.

Ключевые точки:
- `abstract` класс + abstract-метод `hourlyRate()`;
- `protected`: метод `header()` и protected-конструкторы базы;
- `super(...)` — первой строкой конструктора наследника;
- `@Override` + `super.describe()` (GamingPC дополняет) и без (GameConsole заменяет);
- `final` на `GameConsole`;
- поверхностная копия — общая `Zone`; глубокая — конструктор копирования;
- `this`: различение поля и параметра, передача себя в `zone.report(this)`;
- статические поле+метод: счётчик `nextInventoryNumber()`, `normalizeSerial()`;
- `equals`/`hashCode`: приставки равны при совпадении серийного номера.

Деструкторов и правила пяти в Java нет — память освобождает сборщик мусора.

## Сборка и запуск

```bash
javac -encoding UTF-8 -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```
