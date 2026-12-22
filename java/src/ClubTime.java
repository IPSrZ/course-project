// Время предметной области (на диаграмме классов — тип «Время»).
// Неизменяемый value-тип: record из ЛР3. Хранит минуты от полуночи,
// печатается в формате «ЧЧ:ММ». Клуб работает в пределах одного дня,
// поэтому переход через 00:00 не моделируется — это сознательная граница.
public record ClubTime(int minutes) {
    // Компактный конструктор record: инвариант проверяется при создании
    public ClubTime {
        if (minutes < 0 || minutes >= 24 * 60) {
            throw new ClubException("время вне суток: " + minutes + " мин");
        }
    }

    public static ClubTime of(int hours, int minutes) {
        return new ClubTime(hours * 60 + minutes);
    }

    // Разбор «ЧЧ:ММ» — удобен для консольного ввода администратора
    public static ClubTime parse(String text) {
        String[] parts = text.split(":");
        if (parts.length != 2) {
            throw new ClubException("время ожидается в формате ЧЧ:ММ: " + text);
        }
        try {
            return of(Integer.parseInt(parts[0].trim()), Integer.parseInt(parts[1].trim()));
        } catch (NumberFormatException e) {
            throw new ClubException("время ожидается в формате ЧЧ:ММ: " + text);
        }
    }

    public ClubTime plus(int addedMinutes) {
        return new ClubTime(minutes + addedMinutes);
    }

    // Момент позже другого? (строгое сравнение — длительность 0 недопустима)
    public boolean isAfter(ClubTime other) {
        return this.minutes > other.minutes;
    }

    // Сколько минут от other до этого момента
    public int minus(ClubTime other) {
        return this.minutes - other.minutes;
    }

    @Override
    public String toString() {
        return String.format("%02d:%02d", minutes / 60, minutes % 60);
    }
}
