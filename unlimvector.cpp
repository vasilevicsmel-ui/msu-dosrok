#include<iostream>
#include <stdexcept>
class Unlimvector {
	int* data;
	size_t size;
	size_t cap;
	class Proxy {
		Unlimvector& vec;
		size_t index;
	public:
		Proxy(Unlimvector& v, size_t n): vec(v),index(n){}
		Proxy& operator=(int value) {
			if (index >= vec.size) {
				vec.resize(index + 1);
			}
			vec.data[index] = value;
			return *this;
		}
		friend std::ostream& operator<<(std::ostream& os, const Proxy& proxy) {
			if (proxy.index >= proxy.vec.size_) {
				os << 0;
			}
			else {
				os << proxy.vec.data[proxy.index];
			}
			return os;
		}
	};
	void resize(size_t new_size) {
		if (new_size > cap) {
			size_t new_cap = cap == 0 ? 1 : cap;
			while (new_cap < new_size) new_cap *= 2;
			int* new_data = new int[new_cap];
			for (size_t i = 0; i < size; i++) {
				new_data[i] = data[i];
			}
			for (size_t i = size; i < new_size; i++) {
				new_data[i] = 0;
			}
			delete[] data;
			data = new_data;
			capacity = new_capacity;
		}
		size = new_size;
	}
public:
	UnlimitedVector() : data(nullptr), size_(0), capacity_(0) {}

	~UnlimitedVector() { delete[] data; }



	Proxy operator[](size_t index) {
		return Proxy(*this, index);
	}

	size_t size() const { return size_; }

	void print() const {
		std::cout << "Вектор (размер " << size_ << "): ";
		for (size_t i = 0; i < size_; i++) {
			std::cout << data[i] << " ";
		}
		std::cout << "\n";
	}
};
int main() {
	UnlimitedVector v;

	std::cout << "Чтение несуществующих индексов (без (int)):\n";
	std::cout << "v[0] = " << v[0] << "\n";
	std::cout << "v[5] = " << v[5] << "\n";
	std::cout << "v[100] = " << v[100] << "\n";

	std::cout << "\nПрисваивание (автоматическое расширение):\n";
	v[0] = 10;
	v.print();

	v[5] = 50;
	v.print();

	v[10] = 100;
	v.print();

	std::cout << "\nЧтение существующих индексов (без (int)):\n";
	std::cout << "v[0] = " << v[0] << "\n";
	std::cout << "v[5] = " << v[5] << "\n";
	std::cout << "v[10] = " << v[10] << "\n";

	std::cout << "\nЧтение индекса между существующими:\n";
	std::cout << "v[7] = " << v[7] << " (должно быть 0)\n";

	return 0;
}