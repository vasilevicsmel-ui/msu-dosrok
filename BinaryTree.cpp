#include <iostream>
#include <fstream>
struct TreeNode {
	int value;
	TreeNode* left;
	TreeNode* right;
	TreeNode(int val): value(val), left(nullptr), right(nullptr){}

};
class BinaryTree {
	TreeNode* root;
	TreeNode* insert(TreeNode* node, int value) {
		if (node == nullptr) {
			return new TreeNode(value);
		}
		if (value < node->value) {
			node->left = insert(node->left, value);
		}else if (value > node->value) {
			node->right = insert(node->right, value);
		}
		return node;
	}
	TreeNode* findMin(TreeNode* node) const {
		while (node->left != nullptr) {
			node = node->left;
		}
		return node;
	}
	TreeNode* remove(TreeNode* node, int value) {
		if (node == nullptr) return nullptr;
		if (value < node->value) {
			node -> left = remove(node->left, value);
		}else if (value > node->value) {
			node->right = remove(node->right, value);
		}
		else {
			if (node->left == nullptr) {
				TreeNode* tmp = node->right;
				delete node;
				return tmp;
			}
			else if (node->right == nullptr) {
				TreeNode* temp = node->left;
				delete node;
				return temp;
			}
			TreeNode* tmp = findMin(node->right);
			node->value = tmp->value;
			node->right = remove(node->right, tmp->value);
		}
		return node;
	}
	bool search(TreeNode* node, int value) const {
		if (node == nullptr) return false;
		if (value == node->value) return true;
		if (value < node->value) return search(node -> left, value);
		return search(node->right, value);
	}
	void inorder(TreeNode* node) const {
		if (node == nullptr) return;
		inorder(node->left);
		std::cout << node->value << " ";
		inorder(node->right);
	}

	void destroyTree(TreeNode* node) {
		if (node == nullptr) return;
		destroyTree(node->left);
		destroyTree(node->right);
		delete node;
	}
public:
	BinaryTree(): root(nullptr){}
	~BinaryTree() { destroyTree(root); }
	void insert(int value) {
		root = insert(root, value);
	}
	bool search(int value) const {
		return search(root, value);
	}
	void remove(int value) {
		root = remove(root, value);
	}
	void print() const {
		std::cout << " Tree (inorder): ";
		inorder(root);
		std::cout << "\n";
	}
};
int main() {
	BinaryTree bst;

	// Вставка элементов
	int values[] = { 50, 30, 70, 20, 40, 60, 80 };
	for (int val : values) {
		bst.insert(val);
	}

	std::cout << "После вставки:\n";
	bst.print();

	// Поиск
	std::cout << "\nПоиск 40: " << (bst.search(40) ? "Найден" : "Не найден") << "\n";
	std::cout << "Поиск 45: " << (bst.search(45) ? "Найден" : "Не найден") << "\n";

	// Удаление
	std::cout << "\nУдаляем 20 (лист):\n";
	bst.remove(20);
	bst.print();

	std::cout << "\nУдаляем 30 (один ребенок):\n";
	bst.remove(30);
	bst.print();

	std::cout << "\nУдаляем 50 (два ребенка, корень):\n";
	bst.remove(50);
	bst.print();

	return 0;
}