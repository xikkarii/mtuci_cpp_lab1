#include <iostream>
#include <iomanip>
#include <cmath>

namespace {
    const double EPSILON = 1e-6;
    const double X_START = 0.0;
    const double X_END = 1.0;
    const double X_STEP = 0.2;

    const int DIVISOR_FIVE = 5;
    const int PROD_POS_START = 2;
    const int PROD_POS_END = 8;
    const int PROD_POS_STEP = 2;
    const int PROD_NEG_START = 3;
    const int PROD_NEG_END = 9;
    const int PROD_NEG_STEP = 3;
    const int PROD_NEG_SHIFT = 2;

    const int COL_X = 10;
    const int COL_VAL = 16;
    const int COL_N = 8;
    const int PRECISION_SHORT = 2;
    const int PRECISION_LONG = 7;

    const int PARTIAL_3 = 3;
    const int PARTIAL_5 = 5;
    const int PARTIAL_10 = 10;

    void task1() {
        int n = 0;
        int m = 0;
        std::cout << "\n--- Задание 1 ---\n";
        std::cout << "Введите натуральные n и m (m < n): ";
        if (!(std::cin >> n >> m) || n < 1 || m < 1 || m >= n) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка: должны выполняться условия n >= 1, m >= 1 и m < n.\n";
            return;
        }

        double sum = 0.0;
        for (int i = 1; i <= n; ++i) {
            if (i % DIVISOR_FIVE == 0 && i % m != 0) {
                sum += static_cast<double>(i);
            }
        }

        std::cout << std::fixed << std::setprecision(0);
        std::cout << "Сумма чисел от 1 до " << n << ", кратных 5 и не кратных " << m << ": " << sum << "\n";
    }

    void task2() {
        double a = 0.0;
        std::cout << "\n--- Задание 2 ---\n";
        std::cout << "Введите вещественное число a: ";
        if (!(std::cin >> a)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка ввода числа a.\n";
            return;
        }

        double result = 1.0;
        if (a >= 0.0) {
            for (int i = PROD_POS_START; i <= PROD_POS_END; i += PROD_POS_STEP) {
                result *= static_cast<double>(i * i);
            }
            result -= a;
        } else {
            for (int i = PROD_NEG_START; i <= PROD_NEG_END; i += PROD_NEG_STEP) {
                result *= static_cast<double>(i - PROD_NEG_SHIFT);
            }
        }

        std::cout << std::fixed << std::setprecision(PRECISION_LONG);
        std::cout << "Результат вычисления S = " << result << "\n";
    }

    void task3() {
        std::cout << "\n--- Задание 3 (Вариант 1: Y(x) = sin(x)) ---\n";
        std::cout << std::left
                  << std::setw(COL_X) << "x"
                  << std::setw(COL_VAL) << "Y(x)"
                  << std::setw(COL_VAL) << "S(x)"
                  << std::setw(COL_N) << "N" << "\n";

        const int steps = static_cast<int>(std::round((X_END - X_START) / X_STEP));
        for (int step = 0; step <= steps; ++step) {
            const double x = X_START + step * X_STEP;
            const double exactY = std::sin(x);

            double term = x;
            double sumS = term;
            int n = 0;

            while (std::fabs(term) >= EPSILON) {
                ++n;
                const double k = -(x * x) / (static_cast<double>(2 * n) * static_cast<double>(2 * n + 1));
                term *= k;
                sumS += term;
            }

            std::cout << std::left << std::fixed
                      << std::setw(COL_X) << std::setprecision(PRECISION_SHORT) << x
                      << std::setw(COL_VAL) << std::setprecision(PRECISION_LONG) << exactY
                      << std::setw(COL_VAL) << std::setprecision(PRECISION_LONG) << sumS
                      << std::setw(COL_N) << n << "\n";
        }
    }

    void task4() {
        std::cout << "\n--- Задание 4 (Вариант 1: ряд для cos(x)) ---\n";
        double x = 0.0;
        std::cout << "Введите вещественное значение x: ";
        if (!(std::cin >> x)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка ввода x.\n";
            return;
        }

        char repeatN = 'y';
        while (repeatN == 'y' || repeatN == 'Y') {
            int n = 0;
            std::cout << "Введите натуральное число n (количество шагов после 1): ";
            if (!(std::cin >> n) || n < 1) {
                std::cin.clear();
                std::cin.ignore(1024, '\n');
                std::cout << "Ошибка: n должно быть натуральным числом.\n";
                continue;
            }

            double term = 1.0;
            double sumY = term;
            int totalTerms = n + 1;

            std::cout << std::fixed << std::setprecision(PRECISION_LONG);
            if (totalTerms >= PARTIAL_3 && PARTIAL_3 == 1) {
                std::cout << "Промежуточная сумма (3 слагаемых): " << sumY << "\n";
            }

            for (int i = 1; i <= n; ++i) {
                const double k = -(x * x) / (static_cast<double>(2 * i - 1) * static_cast<double>(2 * i));
                term *= k;
                sumY += term;

                const int currentCount = i + 1;
                if (currentCount == PARTIAL_3) {
                    std::cout << "Промежуточная сумма (3 слагаемых):  " << sumY << "\n";
                } else if (currentCount == PARTIAL_5) {
                    std::cout << "Промежуточная сумма (5 слагаемых):  " << sumY << "\n";
                } else if (currentCount == PARTIAL_10) {
                    std::cout << "Промежуточная сумма (10 слагаемых): " << sumY << "\n";
                }
            }

            std::cout << "Итоговое значение y при n = " << n << ": " << sumY << "\n";
            std::cout << "Вычислить y для другого значения n при том же x? (y/n): ";
            std::cin >> repeatN;
        }
    }
}

int main() {
    char cont = 'y';

    while (cont == 'y' || cont == 'Y') {
        int choice = 0;
        std::cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА №2 ===\n";
        std::cout << "1. Задание 1 (сумма чисел, кратных 5 и не кратных m)\n";
        std::cout << "2. Задание 2 (вычисление произведения по условию)\n";
        std::cout << "3. Задание 3 (таблица значений ряда Тейлора)\n";
        std::cout << "4. Задание 4 (вычисление частичных и полной сумм)\n";
        std::cout << "Выберите часть задания (1-4): ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Некорректный ввод пункта меню.\n";
        } else {
            switch (choice) {
                case 1:
                    task1();
                    break;
                case 2:
                    task2();
                    break;
                case 3:
                    task3();
                    break;
                case 4:
                    task4();
                    break;
                default:
                    std::cout << "Пункт меню должен быть от 1 до 4.\n";
                    break;
            }
        }

        std::cout << "\nПродолжить работу? (y/n): ";
        std::cin >> cont;
    }

    return 0;
}
