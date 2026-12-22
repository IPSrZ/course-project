// Поминутный тариф: стоимость растёт пропорционально минутам игры.
public final class PerMinuteTariff extends Tariff {
    public PerMinuteTariff(Money perMinute) {
        super(perMinute);
    }

    @Override
    public Money cost(int minutes) {
        return rate.times(checkedMinutes(minutes));
    }

    @Override
    public String name() {
        return "поминутный (" + rate + " за минуту)";
    }
}
