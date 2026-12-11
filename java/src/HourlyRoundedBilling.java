public final class HourlyRoundedBilling implements PricingPolicy {
    @Override
    public int sessionCost(int hourlyRate, int minutes) {
        return ((minutes + 59) / 60) * hourlyRate; // время округляется ВВЕРХ до целого часа
    }

    @Override
    public String name() {
        return "почасовой тариф (округление вверх)";
    }
}
