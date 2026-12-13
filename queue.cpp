#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_STR_LEN = 256;
const int MAX_QUEUE_SIZE = 20;

class StringQueue {
private:
    char data[MAX_QUEUE_SIZE][MAX_STR_LEN];
    int front;
    int rear;
    int count;

public:
    StringQueue() {
        front = 0;
        rear = 0;
        count = 0;
    }

    void enqueue(const char* str) {
        if (count >= MAX_QUEUE_SIZE) {
            std::cerr << "Очередь переполнена!\n";
            return;
        }
        strcpy(data[rear], str);
        rear = (rear + 1) % MAX_QUEUE_SIZE;
        count++;
    }

    char* dequeue() {
        if (count == 0) return nullptr;
        char* result = data[front];
        front = (front + 1) % MAX_QUEUE_SIZE;
        count--;
        return result;
    }

    bool isFull() const {
        return count >= MAX_QUEUE_SIZE;
    }

    bool isEmpty() const {
        return count == 0;
    }

    int getCount() const {
        return count;
    }
};

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    std::ofstream out("./t0.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    StringQueue queue;
    char word[MAX_STR_LEN];

    while (in >> word) {
        queue.enqueue(word);

        // При заполнении очереди выводим все элементы
        if (queue.isFull()) {
            while (!queue.isEmpty()) {
                char* str = queue.dequeue();
                out << str << "\n";
            }
        }
    }

    // Выводим оставшиеся элементы, если очередь не пуста
    while (!queue.isEmpty()) {
        char* str = queue.dequeue();
        out << str << "\n";
    }

    in.close();
    out.close();

    return 0;
}