#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_STR_LEN = 256;

class StringStack {
private:
    char** data;      // Массив указателей на строки
    int capacity;     // Текущая емкость
    int size;         // Текущий размер

    void reallocate() {
        int new_capacity = capacity * 2;
        char** new_data = new char* [new_capacity];

        // Копируем старые данные
        for (int i = 0; i < size; i++) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

public:
    StringStack(): capacity(10), size(0) {
        
        data = new char* [capacity];
    }

    ~StringStack() {
        for (int i = 0; i < size; i++) {
            delete[] data[i];
        }
        delete[] data;
    }

    void push(const char* str) {
        if (size >= capacity) {
            reallocate();
        }
        data[size] = new char[strlen(str) + 1];
        strcpy(data[size], str);
        size++;
    }

    char* pop() {
        if (size == 0) return nullptr;
        size--;
        return data[size]; // Не удаляем память здесь, чтобы можно было использовать результат
    }

    bool empty() const {
        return size == 0;
    }

    int getSize() const {
        return size;
    }
};

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/t0.txt");
    if (!in) {
        std::cerr << "Ошибка открытия входного файла\n";
        return 1;
    }

    StringStack stack;
    char word[MAX_STR_LEN];

    // Читаем слова из файла
    while (in >> word) {
        stack.push(word);
    }
    in.close();

    // Выводим все элементы стека в файл
    std::ofstream out("./t0.txt");
    if (!out) {
        std::cerr << "Ошибка открытия выходного файла\n";
        return 1;
    }

    while (!stack.empty()) {
        char* str = stack.pop();
        out << str << "\n";
        delete[] str; // Освобождаем память после использования
    }
    out.close();

    return 0;
}