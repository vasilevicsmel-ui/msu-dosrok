#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_STR_LEN = 256;

struct Node {
    char data[MAX_STR_LEN];
    Node* prev; // Указатель на предыдущий элемент
    Node* next; // Указатель на следующий элемент
};

class DoublyLinkedList {
private:
    Node* head; // Фиктивный элемент (голова)
    Node* tail; // Фиктивный элемент (хвост)

public:
    DoublyLinkedList() {
        // Создаем фиктивные элементы
        head = new Node;
        tail = new Node;
        head->next = tail;
        head->prev = nullptr;
        tail->prev = head;
        tail->next = nullptr;
    }

    ~DoublyLinkedList() {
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

        // Вставляем перед tail
        newNode->prev = tail->prev;
        newNode->next = tail;
        tail->prev->next = newNode;
        tail->prev = newNode;
    }

    void printReverse(std::ofstream& out) {
        // Начинаем с tail->prev и идем назад
        Node* current = tail->prev;
        while (current != head) {
            out << current->data << "\n";
            current = current->prev;
        }
    }
};

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    DoublyLinkedList list;
    char word[MAX_STR_LEN];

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