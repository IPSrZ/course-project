public final class PerMinuteBilling implements PricingPolicy {
    @Override
    public int sessionCost(int hourlyRate, int minutes) {
        return (minutes * hourlyRate + 59) / 60; // пропорционально времени, вверх до минуты
    }

    @Override
    public String name() {
        return "поминутный тариф";
    }
}
