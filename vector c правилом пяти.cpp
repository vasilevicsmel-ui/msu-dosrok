#include <iostream>
#include <algorithm>
#include <stdexcept>

class IntVector {
private:
    int* data;
    size_t size_;
    size_t capacity_;

    // Вспомогательная функция для освобождения памяти
    void cleanup() {
        delete[] data;
        data = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

public:
    // ① Конструктор с параметром размера
    explicit IntVector(size_t n = 0)
        : data(nullptr), size_(0), capacity_(n) {
        if (n > 0) {
            data = new int[n];
        }
    }

    // ② Деструктор (Правило пяти: 1/5)
    ~IntVector() {
        delete[] data;
    }

    // ③ Конструктор копирования (Правило пяти: 2/5)
    IntVector(const IntVector& other)
        : data(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data = new int[capacity_];
            for (size_t i = 0; i < size_; i++) {
                data[i] = other.data[i];
            }
        }
    }

    // ④ Оператор присваивания копированием (Правило пяти: 3/5)
    IntVector& operator=(const IntVector& other) {
        if (this != &other) {
            delete[] data;
            data = nullptr;
            size_ = other.size_;
            capacity_ = other.capacity_;
            if (capacity_ > 0) {
                data = new int[capacity_];
                for (size_t i = 0; i < size_; i++) {
                    data[i] = other.data[i];
                }
            }
        }
        return *this;
    }

    // ⑤ Move-конструктор (Правило пяти: 4/5)
    IntVector(IntVector&& other) noexcept
        : data(other.data), size_(other.size_), capacity_(other.capacity_) {
        other.data = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // ⑥ Move-оператор присваивания (Правило пяти: 5/5)
    IntVector& operator=(IntVector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    // Добавление элемента с реаллокацией
    void push_back(int value) {
        if (size_ >= capacity_) {
            size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            int* new_data = new int[new_capacity];
            for (size_t i = 0; i < size_; i++) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            capacity_ = new_capacity;
        }
        data[size_++] = value;
    }

    size_t size() const { return size_; }

    // Оператор [] для чтения (const-версия)
    int operator[](size_t i) const {
        if (i >= size_) throw std::out_of_range("Index out of range");
        return data[i];
    }

    // Оператор [] для записи (не-const версия) — возвращает ссылку
    int& operator[](size_t i) {
        if (i >= size_) throw std::out_of_range("Index out of range");
        return data[i];
    }

    // Сложение с l-value (копируем оба вектора)
    IntVector operator+(const IntVector& other) const {
        size_t max_size = std::max(size_, other.size_);
        IntVector result(max_size);
        result.size_ = max_size;
        for (size_t i = 0; i < max_size; i++) {
            int a = (i < size_) ? data[i] : 0;
            int b = (i < other.size_) ? other.data[i] : 0;
            result.data[i] = a + b;
        }
        return result;
    }

    // Сложение с r-value (используем уже созданный временный объект)
    IntVector operator+(IntVector&& other) const {
        // other — временный объект, его можно модифицировать
        size_t max_size = std::max(size_, other.size_);
        // Расширяем other при необходимости
        if (other.capacity_ < max_size) {
            int* new_data = new int[max_size];
            for (size_t i = 0; i < other.size_; i++) {
                new_data[i] = other.data[i];
            }
            for (size_t i = other.size_; i < max_size; i++) {
                new_data[i] = 0;
            }
            delete[] other.data;
            other.data = new_data;
            other.capacity_ = max_size;
        }
        // Дополняем нулями до max_size и добавляем элементы из *this
        for (size_t i = 0; i < max_size; i++) {
            int a = (i < size_) ? data[i] : 0;
            other.data[i] += a;
        }
        other.size_ = max_size;
        return std::move(other); // Перемещаем, а не копируем!
    }
};

// Тестовая функция
int main() {
    IntVector v1(3);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;

    IntVector v2(3);
    v2[0] = 10; v2[1] = 20; v2[2] = 30;

    // Сложение с l-value
    IntVector v3 = v1 + v2;
    std::cout << "v1 + v2: ";
    for (size_t i = 0; i < v3.size(); i++) {
        std::cout << v3[i] << " ";
    }
    std::cout << "\n";

    // Сложение с r-value (временный объект IntVector(3))
    IntVector v4 = v1 + IntVector(3); // здесь сработает r-value версия
    std::cout << "v1 + temporary: ";
    for (size_t i = 0; i < v4.size(); i++) {
        std::cout << v4[i] << " ";
    }
    std::cout << "\n";

    // Цепочка сложений (демонстрация эффективности move-семантики)
    IntVector v5 = v1 + v2 + IntVector(3);
    std::cout << "v1 + v2 + temp: ";
    for (size_t i = 0; i < v5.size(); i++) {
        std::cout << v5[i] << " ";
    }
    std::cout << "\n";

    return 0;
}