#include <iostream>
#include <vector>

void findPairsWithSum(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = arr.size() - 1;

    std::cout << "Пары с суммой " << target << ":\n";
    bool found = false;

    while (left < right) {
        int sum = arr[left] + arr[right];

        if (sum == target) {
            std::cout << "{" << arr[left] << ", " << arr[right] << "}\n";
            found = true;
            left++;
            right--;
        }
        else if (sum < target) {
            left++; // Сумма слишком мала, увеличиваем левый указатель
        }
        else {
            right--; // Сумма слишком велика, уменьшаем правый указатель
        }
    }

    if (!found) {
        std::cout << "Пар не найдено\n";
    }
}

int main() {
    std::vector<int> arr = { -1, 2, 7, 8, 10, 13, 19 };
    findPairsWithSum(arr, 9);
    // Ожидаемый результат: {-1, 10} и {2, 7}

    std::cout << "\n";
    findPairsWithSum(arr, 15);
    // Ожидаемый результат: {2, 13}

    return 0;
}