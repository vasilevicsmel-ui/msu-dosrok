#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>
const int Max_len_str = 257;
struct Node {
	char data[Max_len_str];
	std::unique_ptr<Node> next;
	Node(const char* str) { strcpy(data.str); }
};
class Stringlist {
	std::unique_ptr<Node> head;
public:
	StringList() { head = std::unique_ptr<Node>(new Node("")); }
	void append(const char* str) {
		Node* current = head.get();
		while (current->next != nullptr) {
			current = current->next.get();
		}
		current->next = std::unique_ptr<Node>(new Node(str));
	}
	void print(std::ofstream& out) {
		Node* current = head->next.get();
		while (current != nullptr) {
			out << current->data << "\n";
			current = current->next.get();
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

	while (in >> word) {
		list.append(word);
	}
	in.close();

	std::ofstream out("./t0.txt");
	if (!out) {
		std::cerr << "Ошибка открытия выходного файла\n";
		return 1;
	}

	list.printAll(out);
	out.close();

	return 0;
}