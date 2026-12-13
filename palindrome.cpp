#include <iostream>
#include <string>
#include <cctype>

bool isPalindrome(const std::string& s) {
    int left = 0;
    int right = s.length() - 1;

    while (left < right) {
        // Пропускаем не-буквы слева
        while (left < right && !std::isalpha(s[left])) {
            left++;
        }
        // Пропускаем не-буквы справа
        while (left < right && !std::isalpha(s[right])) {
            right--;
        }

        if (left < right) {
            // Сравниваем буквы в нижнем регистре
            if (std::tolower(s[left]) != std::tolower(s[right])) {
                return false;
            }
            left++;
            right--;
        }
    }

    return true;
}

int main() {
    std::string tests[] = {
        "Kazak",
        "A roza - upalanalapu Azora!",
        "Do geesesee God?",
        "Madam, I'm Adam",
        "Hello, World!",
        "A man, a plan, a canal: Panama"
    };

    for (const auto& test : tests) {
        std::cout << "\"" << test << "\" -> "
            << (isPalindrome(test) ? "Palindrome" : "No palindrome") << "\n";
    }

    return 0;
}