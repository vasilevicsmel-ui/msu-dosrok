#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <fstream>
#include <algorithm>

class HashSet {
private:
    std::vector<std::list<std::string>> table;
    size_t size_;  // Количество элементов в таблице
    double max_load_factor;  // Порог для рехеширования

    // Простая хеш-функция
    size_t hash(const std::string& key) const {
        size_t h = 0;
        for (char c : key) {
            h = h * 31 + c;
        }
        return h % table.size();
    }

    // Рехеширование: увеличиваем таблицу и перераспределяем элементы
    void rehash() {
        size_t new_size = table.size() * 2;  // Удваиваем размер

        // Создаем новую таблицу
        std::vector<std::list<std::string>> new_table(new_size);

        // Перераспределяем все элементы
        for (auto& bucket : table) {
            for (auto& item : bucket) {
                size_t new_index = hash(item) % new_size;  // Пересчитываем хеш
                new_table[new_index].push_back(item);
            }
        }

        // Заменяем старую таблицу на новую
        table = std::move(new_table);

        std::cout << "[Рехеширование: размер таблицы увеличен до " << new_size << "]\n";
    }

public:
    HashSet(size_t initial_size = 101, double max_load = 1.0)
        : table(initial_size), size_(0), max_load_factor(max_load) {}

    void insert(const std::string& key) {
        // Проверяем, есть ли уже такой элемент
        size_t index = hash(key);
        for (const auto& item : table[index]) {
            if (item == key) return;  // Уже есть, не добавляем
        }

        // Добавляем элемент
        table[index].push_back(key);
        size_++;

        // Проверяем, нужно ли рехеширование
        double load_factor = static_cast<double>(size_) / table.size();
        if (load_factor > max_load_factor) {
            rehash();
        }
    }

    bool contains(const std::string& key) const {
        size_t index = hash(key);
        for (const auto& item : table[index]) {
            if (item == key) return true;
        }
        return false;
    }

    void remove(const std::string& key) {
        size_t index = hash(key);
        auto& bucket = table[index];
        auto it = std::find(bucket.begin(), bucket.end(), key);
        if (it != bucket.end()) {
            bucket.erase(it);
            size_--;
        }
    }

    size_t size() const { return size_; }
    size_t capacity() const { return table.size(); }
    double loadFactor() const { return static_cast<double>(size_) / table.size(); }

    void print() const {
        std::cout << "Хеш-таблица (размер: " << table.size()
            << ", элементов: " << size_
            << ", load factor: " << loadFactor() << "):\n";
        for (size_t i = 0; i < table.size(); i++) {
            if (!table[i].empty()) {
                std::cout << "[" << i << "]: ";
                for (const auto& item : table[i]) {
                    std::cout << item << " ";
                }
                std::cout << "\n";
            }
        }
    }
};

int main() {
    HashSet set(5, 0.8);  // Начинаем с маленькой таблицы для демонстрации рехеширования

    std::cout << "Начальный размер таблицы: " << set.capacity() << "\n\n";

    // Вставляем много элементов, чтобы спровоцировать рехеширование
    std::string words[] = { "apple", "banana", "cherry", "date", "elderberry",
                           "fig", "sisi", "honeydew", "kiwi", "lemon" };

    for (const auto& word : words) {
        std::cout << "Вставляем: " << word << "\n";
        set.insert(word);
        std::cout << "  Размер: " << set.size()
            << ", емкость: " << set.capacity()
            << ", load factor: " << set.loadFactor() << "\n\n";
    }

    std::cout << "\nФинальное состояние таблицы:\n";
    set.print();

    // Тесты
    std::cout << "\nСодержит \"apple\": " << (set.contains("apple") ? "Да" : "Нет") << "\n";
    std::cout << "Содержит \"mango\": " << (set.contains("mango") ? "Да" : "Нет") << "\n";

    std::cout << "\nУдаляем \"banana\"\n";
    set.remove("banana");
    std::cout << "Содержит \"banana\": " << (set.contains("banana") ? "Да" : "Нет") << "\n";

    return 0;
}