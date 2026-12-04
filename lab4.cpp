#include <iostream>
#include <iomanip>
#include <random>
#include <clocale>

namespace {
    const size_t STATIC_ARRAY_SIZE = 8;
    const size_t MIN_DYNAMIC_SIZE = 1;
    const size_t MAX_DYNAMIC_SIZE = 100000;

    const int RANDOM_MIN = 0;
    const int RANDOM_MAX = 99;

    const size_t ZERO_INDEX = 0;
    const size_t ONE_STEP = 1;

    const int COL_METHOD_WIDTH = 24;
    const int COL_CASE_WIDTH = 28;
    const int COL_NUM_WIDTH = 14;
    const int TABLE_LINE_WIDTH = 80;

    struct SortStats {
        size_t comparisons;
        size_t swaps;
    };

    void fillRandom(int* arr, const size_t size, std::default_random_engine& engine, std::uniform_int_distribution<int>& dist) {
        if (arr == nullptr || size == ZERO_INDEX) {
            return;
        }
        for (size_t i = ZERO_INDEX; i < size; ++i) {
            arr[i] = dist(engine);
        }
    }

    void copyArray(const int* source, int* destination, const size_t size) {
        if (source == nullptr || destination == nullptr || size == ZERO_INDEX) {
            return;
        }
        for (size_t i = ZERO_INDEX; i < size; ++i) {
            destination[i] = source[i];
        }
    }

    void printArray(const int* arr, const size_t size) {
        if (arr == nullptr || size == ZERO_INDEX) {
            return;
        }
        std::cout << "[ ";
        for (size_t i = ZERO_INDEX; i < size; ++i) {
            std::cout << arr[i];
            if (i + ONE_STEP < size) {
                std::cout << ", ";
            }
        }
        std::cout << " ]" << std::endl;
    }

    void swapValues(int& a, int& b) {
        const int temp = a;
        a = b;
        b = temp;
    }

    SortStats selectionSort(int* arr, const size_t size, const bool ascending) {
        SortStats stats = { ZERO_INDEX, ZERO_INDEX };
        if (arr == nullptr || size <= ONE_STEP) {
            return stats;
        }

        for (size_t i = ZERO_INDEX; i < size - ONE_STEP; ++i) {
            size_t targetIdx = i;
            for (size_t j = i + ONE_STEP; j < size; ++j) {
                ++stats.comparisons;
                const bool condition = ascending ? (arr[j] < arr[targetIdx]) : (arr[j] > arr[targetIdx]);
                if (condition) {
                    targetIdx = j;
                }
            }
            if (targetIdx != i) {
                swapValues(arr[i], arr[targetIdx]);
                ++stats.swaps;
            }
        }
        return stats;
    }

    SortStats bubbleSort(int* arr, const size_t size, const bool ascending) {
        SortStats stats = { ZERO_INDEX, ZERO_INDEX };
        if (arr == nullptr || size <= ONE_STEP) {
            return stats;
        }

        for (size_t i = ZERO_INDEX; i < size - ONE_STEP; ++i) {
            bool swapped = false;
            for (size_t j = ZERO_INDEX; j < size - ONE_STEP - i; ++j) {
                ++stats.comparisons;
                const bool condition = ascending ? (arr[j] > arr[j + ONE_STEP]) : (arr[j] < arr[j + ONE_STEP]);
                if (condition) {
                    swapValues(arr[j], arr[j + ONE_STEP]);
                    ++stats.swaps;
                    swapped = true;
                }
            }
            if (!swapped) {
                break;
            }
        }
        return stats;
    }

    void printSeparator() {
        for (int i = 0; i < TABLE_LINE_WIDTH; ++i) {
            std::cout << "-";
        }
        std::cout << std::endl;
    }

    void printTableHeader() {
        printSeparator();
        std::cout << std::left
                  << std::setw(COL_METHOD_WIDTH) << "Алгоритм"
                  << std::setw(COL_CASE_WIDTH) << "Тип прогона"
                  << std::setw(COL_NUM_WIDTH) << "Сравнения"
                  << std::setw(COL_NUM_WIDTH) << "Перестановки"
                  << std::endl;
        printSeparator();
    }

    void printTableRow(const char* methodName, const char* caseName, const SortStats stats) {
        std::cout << std::left
                  << std::setw(COL_METHOD_WIDTH) << methodName
                  << std::setw(COL_CASE_WIDTH) << caseName
                  << std::setw(COL_NUM_WIDTH) << stats.comparisons
                  << std::setw(COL_NUM_WIDTH) << stats.swaps
                  << std::endl;
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    std::random_device rd{};
    std::default_random_engine engine(rd());
    std::uniform_int_distribution<int> dist(RANDOM_MIN, RANDOM_MAX);

    std::cout << "=== ЧАСТЬ 1. СТАТИЧЕСКИЙ МАССИВ (размер = " << STATIC_ARRAY_SIZE << ") ===" << std::endl;

    int baseStatic[STATIC_ARRAY_SIZE];
    int selStatic[STATIC_ARRAY_SIZE];
    int bubStatic[STATIC_ARRAY_SIZE];

    fillRandom(baseStatic, STATIC_ARRAY_SIZE, engine, dist);
    copyArray(baseStatic, selStatic, STATIC_ARRAY_SIZE);
    copyArray(baseStatic, bubStatic, STATIC_ARRAY_SIZE);

    std::cout << "Исходный массив: ";
    printArray(baseStatic, STATIC_ARRAY_SIZE);
    std::cout << std::endl;

    const SortStats selAsc1 = selectionSort(selStatic, STATIC_ARRAY_SIZE, true);
    const SortStats bubAsc1 = bubbleSort(bubStatic, STATIC_ARRAY_SIZE, true);

    std::cout << "1. После сортировки по возрастанию:" << std::endl;
    std::cout << "   Выбором:   ";
    printArray(selStatic, STATIC_ARRAY_SIZE);
    std::cout << "   Пузырьком: ";
    printArray(bubStatic, STATIC_ARRAY_SIZE);

    const SortStats selAsc2 = selectionSort(selStatic, STATIC_ARRAY_SIZE, true);
    const SortStats bubAsc2 = bubbleSort(bubStatic, STATIC_ARRAY_SIZE, true);

    std::cout << "2. После повторной сортировки по возрастанию:" << std::endl;
    std::cout << "   Выбором:   ";
    printArray(selStatic, STATIC_ARRAY_SIZE);
    std::cout << "   Пузырьком: ";
    printArray(bubStatic, STATIC_ARRAY_SIZE);

    const SortStats selDesc = selectionSort(selStatic, STATIC_ARRAY_SIZE, false);
    const SortStats bubDesc = bubbleSort(bubStatic, STATIC_ARRAY_SIZE, false);

    std::cout << "3. После сортировки по убыванию:" << std::endl;
    std::cout << "   Выбором:   ";
    printArray(selStatic, STATIC_ARRAY_SIZE);
    std::cout << "   Пузырьком: ";
    printArray(bubStatic, STATIC_ARRAY_SIZE);
    std::cout << std::endl;

    printTableHeader();
    printTableRow("Сортировка выбором", "1. По возрастанию", selAsc1);
    printTableRow("Сортировка пузырьком", "1. По возрастанию", bubAsc1);
    printSeparator();
    printTableRow("Сортировка выбором", "2. Повторно по возр.", selAsc2);
    printTableRow("Сортировка пузырьком", "2. Повторно по возр.", bubAsc2);
    printSeparator();
    printTableRow("Сортировка выбором", "3. По убыванию", selDesc);
    printTableRow("Сортировка пузырьком", "3. По убыванию", bubDesc);
    printSeparator();
    std::cout << std::endl;

    std::cout << "=== ЧАСТЬ 2. ДИНАМИЧЕСКИЙ МАССИВ ===" << std::endl;
    std::cout << "Введите размер динамического массива (от " << MIN_DYNAMIC_SIZE << " до " << MAX_DYNAMIC_SIZE << "): ";

    size_t dynSize = ZERO_INDEX;
    if (!(std::cin >> dynSize) || dynSize < MIN_DYNAMIC_SIZE || dynSize > MAX_DYNAMIC_SIZE) {
        std::cout << "Ошибка: введен некорректный размер массива." << std::endl;
        return 0;
    }

    int* baseDynamic = new int[dynSize];
    int* selDynamic = new int[dynSize];
    int* bubDynamic = new int[dynSize];

    fillRandom(baseDynamic, dynSize, engine, dist);
    copyArray(baseDynamic, selDynamic, dynSize);
    copyArray(baseDynamic, bubDynamic, dynSize);

    const SortStats dynSelStats = selectionSort(selDynamic, dynSize, true);
    const SortStats dynBubStats = bubbleSort(bubDynamic, dynSize, true);

    std::cout << std::endl;
    printTableHeader();
    printTableRow("Сортировка выбором", "Случайный массив", dynSelStats);
    printTableRow("Сортировка пузырьком", "Случайный массив", dynBubStats);
    printSeparator();

    delete[] baseDynamic;
    delete[] selDynamic;
    delete[] bubDynamic;

    baseDynamic = nullptr;
    selDynamic = nullptr;
    bubDynamic = nullptr;

    return 0;
}
