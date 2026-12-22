// Почасовой тариф: время округляется ВВЕРХ до целого часа (тарифная
// практика киберклубов из задания 2). Поэтому 1 минута и 60 минут
// стоят одинаково — один час.
public final class HourlyTariff extends Tariff {
    public HourlyTariff(Money perHour) {
        super(perHour);
    }

    @Override
    public Money cost(int minutes) {
        int hours = (checkedMinutes(minutes) + 59) / 60; // ceil — округление вверх
        return rate.times(hours);
    }

    @Override
    public String name() {
        return "почасовой (" + rate + " за час, округление вверх)";
    }
}
