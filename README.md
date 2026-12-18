# Курсовой проект: администратор киберклуба

Консольная программа: места, клиенты, сеансы, ремонт железа.

## Языки
- C++ — папка `cpp/`
- Java — папка `java/`

## Структура
- `cpp/include` — заголовочные файлы
- `cpp/src` — исходники C++
- `java/src` — исходники Java
- `docs` — описание проекта

## Правила
Ветка `main` защищена. Изменения только через ветки и pull request
(ЛР6/ЛР7 — по договорённости без PR, работы лежат в ветках `lab-06-*` и `lab-07-*`).

## Лабораторная 2 (композиция и агрегация)
Классы: `Hardware` — железо (композиция внутри `Computer`), `Computer` —
игровое место, `Session` — сеанс (агрегация компьютера, не владеет им).

Сборка C++:
```
g++ cpp/src/*.cpp -I cpp/include -o app
./app
```

## ЛР3 (умные указатели)
- `lab-03-cpp`: умные указатели в `cpp/` (владение — `cpp/ownership.md`)
- `lab-03-java`: Java-порт (управляемая память, GC, try-with-resources) в `java/`

## ЛР4 (наследование)
- `lab-04-cpp` / `lab-04-java`: абстрактный `BaseEquipment`, наследники
  `GamingPC` и `GameConsole` (`final`), правило пяти, копирование,
  `equals`/`hashCode` в Java.

## ЛР5 (полиморфизм) — ветки `lab-05-cpp`, `lab-05-java`
- интерфейс `IBookable` (маска `I*`): бронироваться умеют ПК и приставка,
  автомат — нет (`dynamic_cast` / `instanceof` на границе);
- множественное наследование: класс с состоянием + интерфейс;
- раннее и позднее связывание: невиртуальный `Category()` против
  виртуального `Describe()` (в Java — final/static против обычных методов);
- объект поведения `IPricingPolicy` / `PricingPolicy` в `unique_ptr`
  (поминутный, почасовой, фиксированный тарифы) — статическое и
  динамическое конфигурирование;
- исключения предметной области: `ClubError` (уже занято, снимать нечего),
  `InvalidDurationError` (отрицательная длительность); в Java — семейство
  `ClubException` и `finally`.

## ЛР6 (статический полиморфизм, C++20) — ветки `lab-06-cpp`, `lab-06-java`
- перегрузка методов: поиск по фонду клуба по названию и по инвентарному
  номеру (`Club::Find` / `Club.find`);
- класс `Money` (рубли + копейки): операторы `==` и `<=>` (defaulted),
  арифметика `+`/`+=`, `*`/`*=`; в Java операторов нет — методы
  `plus`/`times`;
- дружественный `operator<<` для `Money` (доступ к закрытым полям);
  `operator<<` для иерархии — через виртуальный `Describe()` печатает
  настоящий тип; в Java — пакетный доступ как аналог friend;
- шаблонная функция `TotalCharge<T>` с концептом `Priced`; в Java —
  обобщённый метод `Stats<T extends Number>`;
- шаблонный класс `BookingDesk<T>` с концептом `std::derived_from` и
  шаблонным методом сравнения тарифов; в Java —
  `BookingDesk<T extends BaseEquipment>`.

## ЛР7 (контейнеры, алгоритмы, лямбда-функции) — ветки `lab-07-cpp`, `lab-07-java`
- контейнеры: `vector` — фонд клуба, `list` — лист ожидания, `map` —
  выручка по зонам, `array` + `span` — длительности сеансов (в Java:
  `ArrayList`, `LinkedList`, `TreeMap`, массив + `subList`);
- алгоритмы STL с лямбда-функциями: `find_if`, `sort`, `min_element`,
  `max_element`, `any_of`, `copy_if`, `transform`, `views::filter`,
  `views::transform`, `erase_if`, `remove` + `erase`, `copy`,
  `accumulate` (в Java — Stream API);
- `std::variant` + `std::visit`: оплата сеанса наличными, картой или
  списанием долга (в Java — `sealed interface` + `record` + `switch`);
- захват переменных по значению и по ссылке, захват `[this]`;
- поведение в поле `std::function` / `Consumer` с подменой лямбдой;
- обобщённая лямбда для вывода разных контейнеров.

## Сборка
C++ (команды веток — в `cpp/README.md`; начиная с ЛР6 стандарт C++20):
```
g++ -std=c++20 -Wall -Wextra -I cpp/include cpp/src/*.cpp -o app
./app
```
Java (команды — в `java/README.md`):
```
javac -encoding UTF-8 -d out java/src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

## Эталонные выводы
- `console_output.txt` — вывод C++-части (в ветках лабораторных)
- `console_output_java.txt` — вывод Java-части (в ветках лабораторных)
