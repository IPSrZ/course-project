import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

// Место — центральный класс модели: игровой компьютер с периферией, за
// которым закреплены ровно одна зона и ровно один тариф.
// Связи (диаграмма классов задания 3):
//   Зона — Место ............ агрегация 1 — 1..*: место можно перенести в
//                   другую зону; расформирование зоны места не уничтожает;
//   Место -> Тариф .......... направленная ассоциация * — 1: тариф — общий
//                   справочник, по одному тарифу работают много мест;
//   Место -> Периферия ...... композиция 1 — 1..* (из задания 2: место = ПК
//                   с периферией); кратность 1..* проверяется в конструкторе;
//   Место -> ЗаявкаНаРемонт . композиция 1 — 0..*: заявки рождаются здесь.
// Жизненный цикл ведёт перечисление PlaceState (свободно/занято/сломано/в ремонте).
public final class Place {
    private final int number;                 // номер {readOnly}
    private final Zone zone;                  // агрегация: место живёт дольше зоны
    private final Tariff tariff;              // ассоциация * — 1
    private final List<Hardware> peripherals = new ArrayList<>();
    private final List<RepairTicket> repairTickets = new ArrayList<>();
    private PlaceState state = PlaceState.FREE; // состояние = Свободно по умолчанию
    private Session currentSession;           // активный сеанс (0..1)

    public Place(int number, Zone zone, Tariff tariff, List<Hardware> peripherals) {
        this.number = number;
        this.zone = zone;
        this.tariff = tariff;
        // Кратность 1..* из диаграммы — проверка «не пусто» в конструкторе
        if (peripherals == null || peripherals.isEmpty()) {
            throw new ClubException("место №" + number + " без периферии создать нельзя: кратность 1..*");
        }
        this.peripherals.addAll(peripherals);
        zone.addPlace(this); // обе стороны агрегации заполняются вместе
    }

    // --- запросы {query} -----------------------------------------------------

    // Свободно() : bool {query}. Истинно ТОЛЬКО для состояния «Свободно»:
    // сломанное и «в ремонте» место клиентов не получает (правила 1 и 4
    // из задания 2 живут здесь, в одном месте).
    public boolean isFree() {
        return state == PlaceState.FREE;
    }

    public int number() {
        return number;
    }

    public PlaceState state() {
        return state;
    }

    public Zone zone() {
        return zone;
    }

    public Tariff tariff() {
        return tariff;
    }

    public Session currentSession() {
        return currentSession;
    }

    // Копия истории заявок: историю место отдаёт, но защищает от изменений
    public List<RepairTicket> tickets() {
        return List.copyOf(repairTickets);
    }

    // Открытая (невыполненная) заявка, если есть
    public RepairTicket openTicket() {
        return repairTickets.stream().filter(RepairTicket::isOpen).findFirst().orElse(null);
    }

    // --- жизненный цикл: события диаграммы состояний -------------------------

    // Занять(сеанс): «Свободно» -> «Занято». Вызывается клубом из
    // ОткрытьСеанс после проверок правил.
    public void take(Session session) {
        if (state != PlaceState.FREE) {
            throw new ClubException("место №" + number + " не свободно (" + state + ")");
        }
        state = PlaceState.BUSY;
        currentSession = session;
    }

    // Освободить(): «Занято» -> «Свободно» — сеанс завершён
    public void release() {
        if (state != PlaceState.BUSY) {
            throw new ClubException("место №" + number + " не занято — освобождать нечего");
        }
        state = PlaceState.FREE;
        currentSession = null;
    }

    // ОтметитьСломанным(причина): -> «Сломано», создаётся заявка (композиция).
    // Правило 7: место с активным сеансом в поломку не уходит — сначала сеанс
    // закрывается (это делает клуб в registerBreakdown), иначе отказ.
    // Повторная регистрация по уже сломанному месту отклоняется (UC-5, *a).
    public RepairTicket markBroken(String reason) {
        if (state == PlaceState.BUSY) {
            throw new ClubException("место №" + number + " с активным сеансом нельзя сломать (правило 7)");
        }
        if (state == PlaceState.BROKEN) {
            throw new ClubException("место №" + number + " уже сломано — повторная регистрация отклонена");
        }
        state = PlaceState.BROKEN;
        RepairTicket ticket = new RepairTicket(this, reason);
        repairTickets.add(ticket);
        return ticket;
    }

    // ОтправитьВРемонт(): «Сломано» -> «В ремонте» — заявку забрал техник
    public void sendToRepair() {
        if (state != PlaceState.BROKEN) {
            throw new ClubException("в ремонт переводят только сломанное место (сейчас: " + state + ")");
        }
        state = PlaceState.IN_REPAIR;
    }

    // ЗавершитьРемонт(): «В ремонте» -> «Свободно» — техник выполнил ремонт
    public void finishRepair() {
        if (state != PlaceState.IN_REPAIR) {
            throw new ClubException("ремонт завершают только у места в ремонте (сейчас: " + state + ")");
        }
        state = PlaceState.FREE;
    }

    public String describe() {
        String periphery = peripherals.stream()
                .map(Hardware::toString)
                .collect(Collectors.joining(", "));
        return "№" + number + " [" + zone.name() + "] — " + state
                + ", " + tariff.name() + "; периферия: " + periphery;
    }

    @Override
    public String toString() {
        return describe();
    }
}
