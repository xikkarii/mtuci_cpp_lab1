#include <iostream>
#include <clocale>

namespace {
    const int HOUR_MIN = 0;
    const int HOUR_MAX = 23;
    const int MINUTE_MIN = 0;
    const int MINUTE_MAX = 59;

    const int ZERO = 0;
    const int NOON = 12;
    const int HOURS_IN_HALF_DAY = 12;
    const int TWO_DIGIT_THRESHOLD = 10;

    const int START_MORNING = 5;
    const int START_DAY = 12;
    const int START_EVENING = 18;

    const int MOD_TEN = 10;
    const int MOD_HUNDRED = 100;
    const int EXCEPTION_MIN = 11;
    const int EXCEPTION_MAX = 14;
    const int ONE = 1;
    const int TWO = 2;
    const int FOUR = 4;

    enum class DayPeriod {
        NIGHT,
        MORNING,
        DAY,
        EVENING
    };

    bool isValidTime(const int h, const int m) {
        return (h >= HOUR_MIN && h <= HOUR_MAX) && (m >= MINUTE_MIN && m <= MINUTE_MAX);
    }

    DayPeriod detectPeriod(const int h) {
        if (h >= START_MORNING && h < START_DAY) {
            return DayPeriod::MORNING;
        }
        if (h >= START_DAY && h < START_EVENING) {
            return DayPeriod::DAY;
        }
        if (h >= START_EVENING) {
            return DayPeriod::EVENING;
        }
        return DayPeriod::NIGHT;
    }

    int toTwelveHourFormat(const int h) {
        if (h == ZERO) {
            return HOURS_IN_HALF_DAY;
        }
        if (h > HOURS_IN_HALF_DAY) {
            return h - HOURS_IN_HALF_DAY;
        }
        return h;
    }

    void printTwoDigits(const int value) {
        if (value < TWO_DIGIT_THRESHOLD) {
            std::cout << ZERO;
        }
        std::cout << value;
    }

    void printWordHour(const int h) {
        const int rem100 = h % MOD_HUNDRED;
        const int rem10 = h % MOD_TEN;

        if (rem100 >= EXCEPTION_MIN && rem100 <= EXCEPTION_MAX) {
            std::cout << " часов";
        } else if (rem10 == ONE) {
            std::cout << " час";
        } else if (rem10 >= TWO && rem10 <= FOUR) {
            std::cout << " часа";
        } else {
            std::cout << " часов";
        }
    }

    void printWordMinute(const int m) {
        const int rem100 = m % MOD_HUNDRED;
        const int rem10 = m % MOD_TEN;

        if (rem100 >= EXCEPTION_MIN && rem100 <= EXCEPTION_MAX) {
            std::cout << " минут";
        } else if (rem10 == ONE) {
            std::cout << " минута";
        } else if (rem10 >= TWO && rem10 <= FOUR) {
            std::cout << " минуты";
        } else {
            std::cout << " минут";
        }
    }

    void printPeriodName(const DayPeriod period) {
        switch (period) {
            case DayPeriod::MORNING:
                std::cout << "утра";
                break;
            case DayPeriod::DAY:
                std::cout << "дня";
                break;
            case DayPeriod::EVENING:
                std::cout << "вечера";
                break;
            case DayPeriod::NIGHT:
                std::cout << "ночи";
                break;
        }
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    int inputHours = 0;
    int inputMinutes = 0;

    if (!(std::cin >> inputHours >> inputMinutes) || !isValidTime(inputHours, inputMinutes)) {
        std::cout << "введены недопустимые данные;" << std::endl;
        return 0;
    }

    printTwoDigits(inputHours);
    std::cout << " ";
    printTwoDigits(inputMinutes);
    std::cout << " - ";

    if (inputHours == ZERO && inputMinutes == ZERO) {
        std::cout << "полночь;" << std::endl;
        return 0;
    }

    if (inputHours == NOON && inputMinutes == ZERO) {
        std::cout << "полдень;" << std::endl;
        return 0;
    }

    const DayPeriod period = detectPeriod(inputHours);
    const int convertedHour = toTwelveHourFormat(inputHours);

    std::cout << convertedHour;
    printWordHour(convertedHour);

    if (inputMinutes == ZERO) {
        std::cout << " ";
        printPeriodName(period);
        std::cout << " ровно;" << std::endl;
    } else {
        std::cout << " " << inputMinutes;
        printWordMinute(inputMinutes);
        std::cout << " ";
        printPeriodName(period);
        std::cout << ";" << std::endl;
    }

    return 0;
}
