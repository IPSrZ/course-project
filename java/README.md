# Lab 07 — Java collections, Stream API, sealed + record + switch

Продолжение ЛР 6 (та же иерархия `BaseEquipment` → `GamingPC` /
`GameConsole` / `ArcadeMachine`). Хранение переведено на стандартные
коллекции, ручные циклы заменены потоками (Stream API).

Ключевые точки (аналоги C++-части из ветки `lab-07-cpp`):

| C++ | Java (в проекте) |
|---|---|
| `std::vector<unique_ptr<BaseEquipment>>` | `ArrayList<BaseEquipment>` — фонд |
| `std::list<std::string>` | `LinkedList<String>` — лист ожидания |
| `std::map<std::string, Money>` | `TreeMap<String, Money>` — выручка по зонам |
| `std::array` | массив `Integer[]` |
| `std::span` | `List.subList` — «взгляд» без копирования |
| `std::find_if` | `stream().filter(...).findFirst()` |
| `std::min_element / max_element` | `stream().min(...) / max(...)` |
| `std::copy_if + transform` | `stream().filter(...).map(...).toList()` |
| `std::remove_if + erase` | `removeIf(...)` |
| `std::sort` | `fund.sort(Comparator.comparing(...))` |
| `std::views::filter` | `stream().filter(...)` |
| `std::any_of` | `stream().anyMatch(...)` |
| `std::variant + std::visit` | `sealed interface Payment` + `record`-наследники + `switch` с pattern matching (`PayDesk.process`) |
| лямбда | лямбда-выражение |
| `std::function` в поле | поле `Consumer<String> waitingListHook`, подменяется `setWaitingListHook` |

- **захват**: в Java лямбда захватывает только «эффективно финальные»
  переменные — изменить захваченную переменную после создания лямбды
  компилятор запрещает (в Main показана закомментированная строка, которая
  не собирается);
- **обобщённых лямбд нет**: аналог лямбды с `auto` из C++ — обобщённый
  метод `printAll(List<T>)`, вызываемый для разных типов;
- захват `this`: `titleMatcher()` возвращает лямбду, неявно захватившую
  `this`, — она вызывает `find` именно этого клуба.

## Сборка и запуск

```bash
javac -encoding UTF-8 -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

Эталонный вывод программы — `console_output_java.txt` в корне репозитория.
