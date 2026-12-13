#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    std::vector<std::string> words;
    std::string word;

    // Читаем все слова
    while (in >> word) {
        words.push_back(word);
    }
    in.close();

    // Сортировка через STL-алгоритм
    std::sort(words.begin(), words.end());

    // Вывод в файл
    std::ofstream out("./t0.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    for (const auto& w : words) {
        out << w << "\n";
    }
    out.close();

    return 0;
}