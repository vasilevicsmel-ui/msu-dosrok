#include <iostream>
#include <fstream>
# include <vector>
#include <iterator>
#include <sstream>
int main() {
	std::ifstream in(" / users / staff / staroverov / lectures / images / t3.txt");
	if (!in) { std::cerr << "Bad file\n;"; return 1; }
	std::vector<std::vector<int>> array;
	std::string line;
	while (std::getline(in, line)) {
		std::isstringstream iss(line);
		std::vector <int> row(std::istream_iterator<int>(iss), std::istream_iterator<int>());
		if (!row.empty()) {
			array.push_back(row);
		}
	}
	in.close();
	std::cout << "massive\n";
	for (size_t i = 0; i < array.size(); i++) {
		std::cout << "String" << i << "lenght" << array[i].size();
		for (int val : array[i]) {
			std::cout << val << " ";
		}
		std::cout << "\n";
	}
	return 0;
 }