#pragma once

#include <stdexcept>
#include <string>

namespace cyberclub {

// Нарушение правила предметной области — базовое исключение клуба.
// Непроверяемое: перехватывается на уровне меню администратора,
// сообщая ОТКАЗ с формулировкой правила.
class ClubError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Правило 5: длительность — целое число минут и всегда больше нуля.
class InvalidDurationError final : public ClubError {
public:
    explicit InvalidDurationError(int minutes);
};

// Правило 3: на месте уже есть бронь, интервалы пересекаются.
class AlreadyBookedError final : public ClubError {
public:
    AlreadyBookedError(int placeNumber, const std::string& details);
};

// Подтверждать приход не по чему — брони с таким номером нет.
class NotBookedError final : public ClubError {
public:
    explicit NotBookedError(int bookingId);
};

}  // namespace cyberclub
