# Курсовой проект: администратор киберклуба

Консольная программа: места, клиенты, сеансы, ремонт железа.

## Языки
- C++ — папка cpp/
- Java — папка java/

## Структура
- cpp/include — заголовочные файлы
- cpp/src — исходники C++
- java/src — исходники Java
- docs — описание

## Сборка
C++:
g++ cpp/src/main.cpp -I cpp/include -o app
./app

Java:
cd java/src
javac Main.java
java Main

## Правила
Ветка main защищена. Изменения только через feature-ветку и Pull Request.

## Лабораторная 2 (ветка lab-02)

Классы:
- Hardware — железо (часть)
- Computer — место, композиция Hardware
- Session — сеанс, агрегация Computer (указатель, не владеет)

Сборка:
g++ cpp/src/main.cpp cpp/src/hardware.cpp cpp/src/computer.cpp cpp/src/session.cpp -I cpp/include -o app
./app

## Lab 03
- `lab-03-java`: Java port (managed memory, GC, try-with-resources) in `java/`
- `lab-03-cpp`: C++ smart pointers in `cpp/`

## Lab 04
- `lab-04-cpp`: inheritance — abstract `BaseEquipment`, heirs `GamingPC` / `GameConsole (final)`, in `cpp/`
- `lab-04-java`: the same hierarchy in `java/` (abstract, super(), @Override, final, copy ctor, equals/hashCode)

## Lab 05
- `lab-05-cpp`: polymorphism — interface `IBookable` (I* mask), multiple inheritance,
  early/late binding (`Category()` vs `Describe()`), `dynamic_cast`, behavior object
  `IPricingPolicy` in `std::unique_ptr` (static + dynamic configuration), domain
  exceptions (`ClubError : runtime_error`, `InvalidDurationError : logic_error`),
  `noexcept` dtors/moves, in `cpp/`
- `lab-05-java`: the same in `java/` — interface `Bookable`, `instanceof`, final method
  for early binding, `Comparable`, own exceptions + `finally`
