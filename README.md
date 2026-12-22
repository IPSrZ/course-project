# Курсовой проект: администратор киберклуба

Консольная программа администратора киберклуба в ДВУХ реализациях одной
модели: C++ (основная по плану проекта) и Java. Места с жизненным циклом
«свободно → занято → сломано → в ремонте», картотека клиентов, сеансы
и тарифы (поминутный/почасовой), брони на интервалы времени, заявки
на ремонт и приём оплаты.

Проектная модель — диаграммы из задания 3 (`docs/diagrams`): use-case
и диаграмма классов. Код обеих версий реализует именно эту модель:
Киберклуб, Зона, Место, Клиент, Сеанс, Тариф (абстрактный +
почасовой/поминутный), Бронь, ЗаявкаНаРемонт.

## Структура
- `cpp/include`, `cpp/src` — реализация на C++20 (умные указатели,
  std::variant/std::visit для оплаты, RAII-журнал)
- `java/src` — реализация на Java (sealed-интерфейс Payment, коллекции,
  журнал AutoCloseable)
- `docs/diagrams/src` — исходники диаграмм (draw.io, XML без сжатия)
- `docs/diagrams/export` — экспорт PNG
- `docs/plan.md` — план проекта
- `console_output_java.txt`, `cpp/console_output_cpp.txt` — эталонные выводы
  демо-сценария обеих версий (построчно совпадают)

## Сборка и запуск (JDK 21)
```
cd java
javac -encoding UTF-8 -d out src/*.java
java "-Dstdout.encoding=UTF-8" "-Dfile.encoding=UTF-8" -cp out Main          # меню администратора
java "-Dstdout.encoding=UTF-8" "-Dfile.encoding=UTF-8" -cp out Main --demo   # демо-сценарий
```

## Сборка и запуск (C++20, g++/WinLibs)
```
cd cpp
g++ -std=c++20 -Wall -Wextra -I include src/*.cpp -o app.exe
app.exe           # меню администратора
app.exe --demo    # демо-сценарий
```

## Варианты использования → код (обе версии)
- Открыть сеанс (UC-1) — `Club.openSession`
- Завершить сеанс (UC-3) + include «Рассчитать оплату по тарифу» +
  extend «Удержать стоимость повреждения» — `Club.finishSession`, `Club.takePayment`, `Club.chargeDamage`
- Вести картотеку клиентов — `Club.registerClient`, `Club.findClient`
- Забронировать место (С-2) — `Club.book`, `Club.confirmArrival`
- Зарегистрировать поломку (UC-5) — `Club.registerBreakdown`
- Выполнить ремонт места (актёр Техник) — `Club.sendToRepair`, `Club.finishRepair`

## Правила предметной области → код
| № | Правило | Где живёт |
|---|---------|-----------|
| 1 | Сеанс только на свободном и исправном месте | `Place.isFree` + проверка в `Club.openSession` |
| 2 | Не более одного активного сеанса у клиента | `Club.activeSessionOf` |
| 3 | Брони одного места не пересекаются | `Booking.overlaps` + проверка в `Club.book` |
| 4 | Сломанное/в ремонте место не выдаётся | `PlaceState`, `Place.isFree` |
| 5 | Длительность — целое число минут > 0 | `Tariff.checkedMinutes`, `Session.finish`, `ClubTime` |
| 6 | Оплата по тарифу места и фактической длительности | `Session.cost` → `Tariff.cost` |
| 7 | Сначала закрыть сеанс, потом выводить место из строя | `Club.registerBreakdown` + защита в `Place.markBroken` |
| 8 | Бронь только на будущее время | проверка в `Club.book` |

## Правила работы с репозиторием
Ветка `main` защищена: изменения только через feature-ветку и pull request.
История: лабораторные `lab-02`…`lab-07-*` (PR #2–#13), диаграммы задания 3 —
`course-project-diagrams` (PR #14). Реализация курсового проекта (обе версии,
C++ и Java) — ветка `course-project-java`, pull request № 15.
