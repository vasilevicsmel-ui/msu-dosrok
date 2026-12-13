#include <iostream>
#include <fstream>
#include <vector>
#include <list>

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t2.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    int K;
    std::cout << "Введите K: ";
    std::cin >> K;

    if (K <= 0) {
        std::cerr << "K должно быть положительным\n";
        return 1;
    }

    // Создаем вектор из K списков
    std::vector<std::list<int>> lists(K);

    // Читаем числа и распределяем по спискам
    int num;
    while (in >> num) {
        int index = num % K;
        if (index < 0) index += K; // Обработка отрицательных чисел
        lists[index].push_back(num);
    }
    in.close();

    // Выводим результаты в файл
    std::ofstream out("./t2.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    // Перебираем через итераторы (как требуется в условии)
    for (auto listIt = lists.begin(); listIt != lists.end(); ++listIt) {
        bool first = true;
        for (auto elemIt = listIt->begin(); elemIt != listIt->end(); ++elemIt) {
            if (!first) out << " ";
            out << *elemIt;
            first = false;
        }
        out << "\n";
    }
    out.close();

    return 0;
}