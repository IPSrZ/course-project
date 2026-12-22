import java.util.Objects;

// Клиент — сущность картотеки (диаграмма классов: имя, баланс = 0).
// Баланс — депозит клиента в клубе. Ограничение с диаграммы «{баланс не
// может стать отрицательным}» живёт в withdraw(): если денег не хватает,
// возвращается false — так фиксируется долг (UC-3, расширение 4a).
public final class Client {
    private final String name;                        // имя
    private Money balance = Money.ofRubles(0);        // баланс = 0

    public Client(String name) {
        if (name == null || name.isBlank()) {
            throw new ClubException("имя клиента не может быть пустым");
        }
        this.name = name.trim();
    }

    // ВнестиОплату(сумма) : void — клиент пополняет депозит
    public void deposit(Money amount) {
        if (amount == null || amount.totalKopecks() < 0) {
            throw new ClubException("взнос не может быть отрицательным");
        }
        balance = balance.plus(amount);
    }

    // Списать(сумма) : bool — удержание за сеанс или за повреждение.
    // Возвращает false, если после списания баланс ушёл бы в минус.
    public boolean withdraw(Money amount) {
        if (amount == null || amount.totalKopecks() <= 0) {
            throw new ClubException("сумма списания должна быть положительной");
        }
        if (balance.compareTo(amount) < 0) {
            return false; // {баланс не может стать отрицательным}
        }
        balance = balance.plus(amount.negate());
        return true;
    }

    public String name() {
        return name;
    }

    public Money balance() {
        return balance;
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof Client other)) {
            return false;
        }
        return name.equals(other.name);
    }

    @Override
    public int hashCode() {
        return Objects.hash(name);
    }

    @Override
    public String toString() {
        return name + " (баланс: " + balance + ")";
    }
}
