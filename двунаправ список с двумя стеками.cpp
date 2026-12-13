#include <iostream>
#include <fstream>
#include <stack>
#include <cstring>

const int MAX_STR_LEN = 256;

class DoublyLinkedListViaStacks {
private:
    std::stack<std::string> frontStack; // Стек для прямой итерации
    std::stack<std::string> backStack;  // Стек для обратной итерации

public:
    void append(const std::string& str) {
        // Добавляем в frontStack
        frontStack.push(str);
    }

    void printReverse(std::ofstream& out) {
        // Переносим все элементы из frontStack в backStack
        // Это инвертирует порядок (LIFO)
        while (!frontStack.empty()) {
            backStack.push(frontStack.top());
            frontStack.pop();
        }

        // Теперь backStack содержит элементы в обратном порядке
        // Но нам нужно вывести их еще раз в обратном порядке,
        // поэтому переносим обратно в frontStack и выводим
        while (!backStack.empty()) {
            std::string str = backStack.top();
            backStack.pop();
            frontStack.push(str);
            out << str << "\n";
        }
    }
};

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    DoublyLinkedListViaStacks list;
    std::string word;

    while (in >> word) {
        list.append(word);
    }
    in.close();

    std::ofstream out("./t0.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    list.printReverse(out);
    out.close();

    return 0;
}