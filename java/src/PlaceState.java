// Состояние места — перечисление с диаграммы классов задания 3:
// Свободно / Занято / Сломано / В ремонте.
// Жизненный цикл места (описание задания 2):
//   свободно -> занято -> свободно            (обычный сеанс)
//   свободно|занято -> сломано -> в ремонте -> свободно   (поломка и ремонт)
public enum PlaceState {
    FREE("Свободно"),
    BUSY("Занято"),
    BROKEN("Сломано"),
    IN_REPAIR("В ремонте");

    private final String label;

    PlaceState(String label) {
        this.label = label;
    }

    @Override
    public String toString() {
        return label;
    }
}
