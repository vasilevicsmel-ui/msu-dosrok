#include <iostream>
#include <stdexcept>
#include <algorithm>

class IntVector {
private:
    int* data;
    size_t size_;
    size_t capacity_;

    void cleanup() {
        delete[] data;
        data = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

public:
    // ========== ИТЕРАТОРЫ ==========

    // Обычный итератор
    class iterator {
    private:
        int* ptr;
    public:
        iterator(int* p) : ptr(p) {}

        int& operator*() { return *ptr; }
        int* operator->() { return ptr; }

        iterator& operator++() { ++ptr; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++ptr; return tmp; }

        iterator& operator--() { --ptr; return *this; }
        iterator operator--(int) { iterator tmp = *this; --ptr; return tmp; }

        bool operator==(const iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    // Const итератор
    class const_iterator {
    private:
        const int* ptr;
    public:
        const_iterator(const int* p) : ptr(p) {}

        const int& operator*() const { return *ptr; }
        const int* operator->() const { return ptr; }

        const_iterator& operator++() { ++ptr; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++ptr; return tmp; }

        const_iterator& operator--() { --ptr; return *this; }
        const_iterator operator--(int) { const_iterator tmp = *this; --ptr; return tmp; }

        bool operator==(const const_iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    // Reverse итератор
    class reverse_iterator {
    private:
        int* ptr;
    public:
        reverse_iterator(int* p) : ptr(p) {}

        int& operator*() { return *ptr; }
        int* operator->() { return ptr; }

        reverse_iterator& operator++() { --ptr; return *this; }
        reverse_iterator operator++(int) { reverse_iterator tmp = *this; --ptr; return tmp; }

        reverse_iterator& operator--() { ++ptr; return *this; }
        reverse_iterator operator--(int) { reverse_iterator tmp = *this; ++ptr; return tmp; }

        bool operator==(const reverse_iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const reverse_iterator& other) const { return ptr != other.ptr; }
    };

    // Методы получения итераторов
    iterator begin() { return iterator(data); }
    iterator end() { return iterator(data + size_); }

    const_iterator begin() const { return const_iterator(data); }
    const_iterator end() const { return const_iterator(data + size_); }
    const_iterator cbegin() const { return const_iterator(data); }
    const_iterator cend() const { return const_iterator(data + size_); }

    reverse_iterator rbegin() { return reverse_iterator(data + size_ - 1); }
    reverse_iterator rend() { return reverse_iterator(data - 1); }

    // ========== ПРАВИЛО ПЯТИ ==========

    explicit IntVector(size_t n = 0)
        : data(nullptr), size_(0), capacity_(n) {
        if (n > 0) data = new int[n];
    }

    ~IntVector() { delete[] data; }

    IntVector(const IntVector& other)
        : data(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data = new int[capacity_];
            for (size_t i = 0; i < size_; i++) data[i] = other.data[i];
        }
    }

    IntVector& operator=(const IntVector& other) {
        if (this != &other) {
            delete[] data;
            data = nullptr;
            size_ = other.size_;
            capacity_ = other.capacity_;
            if (capacity_ > 0) {
                data = new int[capacity_];
                for (size_t i = 0; i < size_; i++) data[i] = other.data[i];
            }
        }
        return *this;
    }

    IntVector(IntVector&& other) noexcept
        : data(other.data), size_(other.size_), capacity_(other.capacity_) {
        other.data = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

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

    // ========== МЕТОДЫ ==========

    void push_back(int value) {
        if (size_ >= capacity_) {
            size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            int* new_data = new int[new_capacity];
            for (size_t i = 0; i < size_; i++) new_data[i] = data[i];
            delete[] data;
            data = new_data;
            capacity_ = new_capacity;
        }
        data[size_++] = value;
    }

    size_t size() const { return size_; }

    int& operator[](size_t i) {
        if (i >= size_) throw std::out_of_range("Index out of range");
        return data[i];
    }

    const int& operator[](size_t i) const {
        if (i >= size_) throw std::out_of_range("Index out of range");
        return data[i];
    }
};

int main() {
    IntVector v;
    for (int i = 1; i <= 5; i++) v.push_back(i * 10);

    std::cout << "Прямой обход (iterator): ";
    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    std::cout << " (reverse_iterator): ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    std::sort(v.rbegin(), v.rend());
    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // Изменение через итератор
    std::cout << "Умножаем каждый элемент на 2: ";
    for (auto it = v.begin(); it != v.end(); ++it) {
        *it *= 2;
    }
    for (auto it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    return 0;
}