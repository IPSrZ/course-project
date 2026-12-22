# C++: консольный администратор киберклуба

Вторая реализация курсового проекта по той же модели (диаграммы задания 3,
docs/diagrams). Стандарт C++20, сборка g++ (WinLibs), `new`/`delete` не
используются — владение на умных указателях (`unique_ptr`).

Состав (cpp/include + cpp/src):
- модель: `club.hpp/.cpp` (Киберклуб), `zone.hpp/.cpp` (Зона), `place.hpp/.cpp`
  + `place_state.hpp` (Место и перечисление состояний), `client.hpp/.cpp`
  (Клиент), `session.hpp/.cpp` (Сеанс), `tariff.hpp/.cpp` (абстрактный Тариф
  + Поминутный/Почасовой), `booking.hpp/.cpp` (Бронь), `repair_ticket.hpp/.cpp`
  (ЗаявкаНаРемонт), `hardware.hpp/.cpp` (периферия);
- типы предметной области: `money.hpp/.cpp` (Деньги: ==, <=>, +/+=, */*=,
  friend operator<< — ЛР6), `club_time.hpp/.cpp` (Время);
- оплата: `payment.hpp/.cpp` — `std::variant<CashPayment, CardPayment,
  DebtPayment>` + `std::visit` с обобщённой лямбдой (ЛР7);
- `journal.hpp/.cpp` — ремонтный журнал с RAII (аналог Java-журнала с
  AutoCloseable из ЛР3);
- `club_error.hpp/.cpp` — семейство исключений правил домена;
- `main.cpp` — интерактивное меню администратора и демо-сценарий `--demo`.

## Сборка и запуск

```bash
g++ -std=c++20 -Wall -Wextra -I include src/*.cpp -o app.exe
app.exe           # меню
app.exe --demo    # демо-сценарий (вывод = console_output_cpp.txt в корне репо)
```

Вывод демо-сценария ПОСТРОЧНО совпадает с Java-версией
(`console_output_java.txt`) кроме имён механизмов в двух служебных строках
(RAII вместо AutoCloseable, std::map вместо TreeMap) — перенос правил
выполнен без изменений. Папка `out/`/`app.exe` в репозиторий не коммитится.
