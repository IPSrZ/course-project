// Тариф — абстрактный класс с диаграммы классов: «правило расчёта стоимости
// сеанса». Ставка {readOnly}: поле final, после создания тариф неизменяем.
// Операция Стоимость(минуты) объявлена АБСТРАКТНОЙ, потому что наследники
// реализуют её по-разному (обоснование иерархии из задания 3):
//   ПоминутныйТариф — пропорционально минутам,
//   ПочасовойТариф  — с округлением времени вверх до целого часа.
public abstract class Tariff {
    protected final Money rate; // ставка: за минуту или за час — решает наследник

    protected Tariff(Money rate) {
        this.rate = rate;
    }

    public Money rate() {
        return rate;
    }

    // Правило 5 из задания 2: длительность — целое число минут и всегда
    // больше нуля. Проверка общая для всех наследников.
    protected int checkedMinutes(int minutes) {
        if (minutes <= 0) {
            throw new InvalidDurationException(minutes);
        }
        return minutes;
    }

    // {abstract}: каждый наследник считает по-своему — здесь полиморфизм
    public abstract Money cost(int minutes);

    public abstract String name();
}
