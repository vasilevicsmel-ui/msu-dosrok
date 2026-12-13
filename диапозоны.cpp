#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>

std::string compressRanges(std::vector<int> arr) {
    if (arr.empty()) return "";

    // Удаляем дубликаты и сортируем
    std::sort(arr.begin(), arr.end());
    arr.erase(std::unique(arr.begin(), arr.end()), arr.end());

    std::ostringstream result;
    int start = arr[0];
    int prev = arr[0];

    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] == prev + 1) {
            // Продолжаем диапазон
            prev = arr[i];
        }
        else {
            // Конец диапазона
            if (start == prev) {
                result << start;
            }
            else {
                result << start << "-" << prev;
            }
            result << ",";
            start = arr[i];
            prev = arr[i];
        }
    }

    // Последний диапазон
    if (start == prev) {
        result << start;
    }
    else {
        result << start << "-" << prev;
    }

    return result.str();
}

int main() {
    std::vector<int> test1 = { 1, 4, 5, 2, 3, 9, 8, 11, 0 };
    std::cout << "Тест 1: " << compressRanges(test1) << "\n";
    // Ожидаемый результат: "0-5,8-9,11"

    std::vector<int> test2 = { 1, 4, 3, 2 };
    std::cout << "Тест 2: " << compressRanges(test2) << "\n";
    // Ожидаемый результат: "1-4"

    std::vector<int> test3 = { 1, 4 };
    std::cout << "Тест 3: " << compressRanges(test3) << "\n";
    // Ожидаемый результат: "1,4"

    return 0;
}