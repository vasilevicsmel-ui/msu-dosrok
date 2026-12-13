#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>

const int MAX_STR_LEN = 256;

struct Node {
    char data[MAX_STR_LEN];
    std::weak_ptr<Node> prev; // weak_ptr, чтобы избежать циклических ссылок
    std::shared_ptr<Node> next;

    Node(const char* str) {
        strcpy(data, str);
    }
};

class DoublyLinkedList {
private:
    std::shared_ptr<Node> head; // Фиктивный элемент
    std::shared_ptr<Node> tail; // Фиктивный элемент

public:
    DoublyLinkedList() {
        head = std::make_shared<Node>("");
        tail = std::make_shared<Node>("");
        head->next = tail;
        tail->prev = head;
    }

    void append(const char* str) {
        auto newNode = std::make_shared<Node>(str);

        // Вставляем перед tail
        newNode->prev = tail->prev;
        newNode->next = tail;
        tail->prev.lock()->next = newNode;
        tail->prev = newNode;
    }

    void printReverse(std::ofstream& out) {
        auto current = tail->prev.lock();
        while (current != head) {
            out << current->data << "\n";
            current = current->prev.lock();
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