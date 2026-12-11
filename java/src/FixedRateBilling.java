public final class FixedRateBilling implements PricingPolicy {
    private final int flatPrice; // одна цена за сеанс, длительность не важна

    public FixedRateBilling(int flatPrice) {
        this.flatPrice = flatPrice;
    }

    @Override
    public int sessionCost(int hourlyRate, int minutes) {
        return flatPrice; // длительность игнорируется
    }

    @Override
    public String name() {
        return "фиксированный тариф (" + flatPrice + " руб за сеанс)";
    }
}
