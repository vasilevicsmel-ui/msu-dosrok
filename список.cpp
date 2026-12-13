#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_STR_LEN = 256;

struct Node {
    char data[MAX_STR_LEN];
    Node* next;
};

class StringList {
private:
    Node* head; // Фиктивный элемент (голова списка)

public:
    StringList() {
        // Создаем фиктивный элемент
        head = new Node;
        head->next = nullptr;
    }

    ~StringList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    void append(const char* str) {
        Node* newNode = new Node;
        strcpy(newNode->data, str);
        newNode->next = nullptr;

        // Ищем последний элемент
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }

    void printAll(std::ofstream& out) {
        // Начинаем с head->next, так как head - фиктивный элемент
        Node* current = head->next;
        while (current != nullptr) {
            out << current->data << "\n";
            current = current->next;
        }
    }
};

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    StringList list;
    char word[MAX_STR_LEN];

    // Читаем слова и добавляем в список
    while (in >> word) {
        list.append(word);
    }
    in.close();

    // Выводим все элементы в файл
    std::ofstream out("./t0.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    list.printAll(out);
    out.close();

    return 0;
}