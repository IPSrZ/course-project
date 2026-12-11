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
- `lab-04-java`: inheritance in `java/` — abstract `BaseEquipment`, heirs `GamingPC` /
  `GameConsole (final)`, super(), @Override, copy ctor, equals/hashCode

## Lab 05
- `lab-05-java`: polymorphism — interface `Bookable` (Java naming, no I prefix), multiple
  inheritance `extends BaseEquipment implements Bookable`, early binding via final/static
  methods vs virtual `describe()`, `instanceof`, `Comparable` (sort by title), behavior
  object `PricingPolicy` (static + dynamic via `setPricing`), own exceptions
  (`ClubException` family) and `finally`, in `java/`
- `lab-05-cpp`: the same in C++ — `IBookable`, `dynamic_cast`, `IPricingPolicy` in
  `std::unique_ptr`, `runtime_error`/`logic_error` hierarchy, `noexcept` moves
